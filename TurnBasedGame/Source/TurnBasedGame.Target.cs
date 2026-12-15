using UnrealBuildTool;
using System.Collections.Generic;

public class TurnBasedGameTarget : TargetRules
{
	public TurnBasedGameTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("TurnBasedGame");

		// the game doesn't use the default engine plugins, keeps the build small
		bAllowEnginePluginsEnabledByDefault = false;
	}
}
