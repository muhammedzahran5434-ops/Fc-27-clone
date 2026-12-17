using UnrealBuildTool;
using System.Collections.Generic;

public class UltimateFootball27Target : TargetRules
{
    public UltimateFootball27Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("UltimateFootball27");
    }
}