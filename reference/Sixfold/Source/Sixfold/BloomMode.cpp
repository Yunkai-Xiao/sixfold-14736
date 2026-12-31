#include "BloomMode.h"
#include "BloomHUD.h"
#include "Modules/ModuleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Sixfold, "Sixfold");

ABloomMode::ABloomMode() {
    DefaultPawnClass=nullptr;
    HUDClass=ABloomHUD::StaticClass();
}
