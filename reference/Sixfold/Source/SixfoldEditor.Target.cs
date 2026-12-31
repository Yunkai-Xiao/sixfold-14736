using UnrealBuildTool;

public class SixfoldEditorTarget : TargetRules
{
    public SixfoldEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Sixfold");
    }
}
