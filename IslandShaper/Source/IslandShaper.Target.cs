using UnrealBuildTool;
using System.Collections.Generic;

public class IslandShaperTarget : TargetRules
{
	public IslandShaperTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("IslandShaper");

		// the game doesn't use the default engine plugins, keeps the build small
		bAllowEnginePluginsEnabledByDefault = false;
	}
}
