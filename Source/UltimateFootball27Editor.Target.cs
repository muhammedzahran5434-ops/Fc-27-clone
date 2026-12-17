using UnrealBuildTool;
using System.Collections.Generic;

public class UltimateFootball27EditorTarget : TargetRules
{
    public UltimateFootball27EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("UltimateFootball27");
    }
}