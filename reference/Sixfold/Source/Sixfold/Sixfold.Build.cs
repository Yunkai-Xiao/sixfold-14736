using UnrealBuildTool;

public class Sixfold : ModuleRules
{
    public Sixfold(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "SlateCore", "Slate"
        });
    }
}
