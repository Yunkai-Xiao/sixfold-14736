using UnrealBuildTool;

public class BudLab : ModuleRules
{
    public BudLab(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore", "SlateCore", "Slate"
        });
    }
}
