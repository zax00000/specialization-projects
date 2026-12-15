#include "ISTrack.h"

void FISTrack::Build(const TArray<FVector>& Positions, float TangentLength)
{
	Points.Reset();
	for (int32 Index = 0; Index < Positions.Num(); Index++)
	{
		// the tangent points the average way of coming in from the previous point and going on to the next one
		const FVector Previous = Positions[FMath::Max(Index - 1, 0)];
		const FVector Next = Positions[FMath::Min(Index + 1, Positions.Num() - 1)];
		const FVector Direction = (Positions[Index] - Previous).GetSafeNormal() + (Next - Positions[Index]).GetSafeNormal();

		FISTrackPoint Point;
		Point.Position = Positions[Index];
		Point.Tangent = Direction.GetSafeNormal() * TangentLength;
		Points.Add(Point);
	}

	// the length of every part, measured with 20 short straight steps
	for (int32 Index = 1; Index < Points.Num(); Index++)
	{
		float PartLength = 0.f;
		FVector Last = Points[Index - 1].Position;
		for (int32 Step = 1; Step <= 20; Step++)
		{
			const FVector Location = GetBezier(Points[Index - 1], Points[Index], Step / 20.f);
			PartLength += FVector::Dist(Last, Location);
			Last = Location;
		}
		Points[Index].Distance = Points[Index - 1].Distance + PartLength;
	}
	Length = Points.Num() > 0 ? Points.Last().Distance : 0.f;
}

void FISTrack::GetPose(float Distance, FVector& Location, FVector& Forward) const
{
	// the part the distance is on ends at the first point that is further along
	int32 Index = 1;
	while (Index < Points.Num() - 1 && Distance > Points[Index].Distance)
	{
		Index++;
	}
	// how far along that part, from 0 to 1
	const float Alpha = FMath::Clamp(FMath::GetRangePct(Points[Index - 1].Distance, Points[Index].Distance, Distance), 0.f, 1.f);
	Location = GetBezier(Points[Index - 1], Points[Index], Alpha);
	Forward = GetBezierForward(Points[Index - 1], Points[Index], Alpha).GetSafeNormal();
}

FVector FISTrack::GetBezier(const FISTrackPoint& A, const FISTrackPoint& B, float T)
{
	// four control points: the two ends and one tangent away from each end
	const FVector P0 = A.Position;
	const FVector P1 = A.Position + A.Tangent;
	const FVector P2 = B.Position - B.Tangent;
	const FVector P3 = B.Position;
	const float U = 1.f - T;
	return P0 * (U * U * U) + P1 * (3.f * U * U * T) + P2 * (3.f * U * T * T) + P3 * (T * T * T);
}

FVector FISTrack::GetBezierForward(const FISTrackPoint& A, const FISTrackPoint& B, float T)
{
	// the derivative of the curve above
	const FVector P0 = A.Position;
	const FVector P1 = A.Position + A.Tangent;
	const FVector P2 = B.Position - B.Tangent;
	const FVector P3 = B.Position;
	const float U = 1.f - T;
	return (P1 - P0) * (3.f * U * U) + (P2 - P1) * (6.f * U * T) + (P3 - P2) * (3.f * T * T);
}
