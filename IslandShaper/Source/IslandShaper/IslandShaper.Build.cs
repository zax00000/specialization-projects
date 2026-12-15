using UnrealBuildTool;

public class IslandShaper : ModuleRules
{
	public IslandShaper(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"UMG",
			"ProceduralMeshComponent"
		});
	}
}
