// smidgens @ github

#include "SMUtils.h"
#include "Misc/MessageDialog.h"
#include "Modules/ModuleManager.h"
#include "Misc/Paths.h"
#include "HAL/PlatformProcess.h"

#define LOCTEXT_NAMESPACE "FSMUtilsModule"

void FSMUtilsModule::StartupModule()
{
}

void FSMUtilsModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSMUtilsModule, SMUtils)
