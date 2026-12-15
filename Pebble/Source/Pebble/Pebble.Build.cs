using UnrealBuildTool;

public class Pebble : ModuleRules
{
	public Pebble(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"PhysicsCore",
			"UMG",
			"Slate",
			"SlateCore"
		});
	}
}