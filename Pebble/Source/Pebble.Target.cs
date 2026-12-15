using UnrealBuildTool;
using System.Collections.Generic;

public class PebbleTarget : TargetRules
{
	public PebbleTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("Pebble");

        // smaller build size by default
        bAllowEnginePluginsEnabledByDefault = false;
	}
}