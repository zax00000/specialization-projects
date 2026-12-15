#pragma once

#include "CoreMinimal.h"

// one point of a track: the curve goes through Position, the Tangent sets how it leaves and enters the point
struct FISTrackPoint
{
	FVector Position = FVector::ZeroVector;
	FVector Tangent = FVector::ZeroVector;
	// along the track, from the first point
	float Distance = 0.f;
};

// a smooth track through a list of points, every part between two points is a cubic Bezier curve.
// A track that is used has at least two points.
struct FISTrack
{
	TArray<FISTrackPoint> Points;
	float Length = 0.f;

	// the curve goes through all the positions, TangentLength sets how round its corners are
	void Build(const TArray<FVector>& Positions, float TangentLength);

	// where the track is at that distance from its start, and the direction it goes in there
	void GetPose(float Distance, FVector& Location, FVector& Forward) const;

private:
	static FVector GetBezier(const FISTrackPoint& A, const FISTrackPoint& B, float T);
	static FVector GetBezierForward(const FISTrackPoint& A, const FISTrackPoint& B, float T);
};
