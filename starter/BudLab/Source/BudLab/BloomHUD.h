#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BloomHUD.generated.h"

namespace Conservatory { struct Run; }

UCLASS()
class ABloomHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> Prints;
    TSharedPtr<Conservatory::Run> Session;
};
