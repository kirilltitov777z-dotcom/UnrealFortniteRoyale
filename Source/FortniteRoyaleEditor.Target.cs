using UnrealBuildTool;
using System.Collections.Generic;

public class FortniteRoyaleEditorTarget : TargetRules
{
    public FortniteRoyaleEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("FortniteRoyale");
    }
}
