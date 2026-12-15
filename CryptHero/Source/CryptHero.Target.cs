using UnrealBuildTool;
using System.Collections.Generic;

public class CryptHeroTarget : TargetRules
{
	public CryptHeroTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("CryptHero");

		// the game doesn't use the default engine plugins, keeps the build small
		bAllowEnginePluginsEnabledByDefault = false;
	}
}
