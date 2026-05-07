//Easy Multi Save - Copyright (C) 2025 by Michael Hegemann.  

#include "EMSAsyncCheck.h"
#include "EMSObject.h"

UEMSAsyncCheck* UEMSAsyncCheck::CheckSaveFiles(UObject* WorldContextObject, ESaveFileCheckType CheckType, FString CustomSaveName)
{
	if (UEMSObject* EMSObject = UEMSObject::Get(WorldContextObject))
	{
		if (!EMSObject->IsAsyncSaveOrLoadTaskActive())
		{
			UEMSAsyncCheck* CheckTask = NewObject<UEMSAsyncCheck>(GetTransientPackage());
			CheckTask->EMS = EMSObject;
			CheckTask->Type = CheckType;
			CheckTask->SaveFileName = CustomSaveName;
			return CheckTask;
		}
	}

	return nullptr;
}

void UEMSAsyncCheck::Activate()
{
	if (EMS)
	{
		UE_LOG(LogEasyMultiSave, Log, TEXT("Current Package Version: %d"), GPackageFileUEVersion.ToValue());
		EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::StartCheck);
	}
}

void UEMSAsyncCheck::StartCheck()
{
	if (Type == ESaveFileCheckType::CheckForCustom)
	{
		EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CheckCustom);
	}
	else if (Type == ESaveFileCheckType::CheckForCustomSlot)
	{
		EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CheckCustomSlot);
	}
	else if (Type == ESaveFileCheckType::CheckForSlotOnly)
	{
		EMS->CheckSaveGameVersion(EDataLoadType::DATA_Object, EMS->SlotInfoSaveFile());
		EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CompleteCheck);
	}
	else
	{
		EMS->CheckSaveGameVersion(EDataLoadType::DATA_Object, EMS->SlotInfoSaveFile());
		EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CheckPlayer);
	}
}

void UEMSAsyncCheck::CheckPlayer()
{
	EMS->CheckSaveGameVersion(EDataLoadType::DATA_Player, EMS->PlayerSaveFile());
	EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CheckLevel);
}

void UEMSAsyncCheck::CheckLevel()
{
	EMS->CheckSaveGameVersion(EDataLoadType::DATA_Level, EMS->ActorSaveFile());
	EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CompleteCheck);
}

void UEMSAsyncCheck::CheckCustom()
{
	EMS->CheckSaveGameVersion(EDataLoadType::DATA_Object, EMS->CustomSaveFile(SaveFileName, FString()));
	EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CompleteCheck);
}

void UEMSAsyncCheck::CheckCustomSlot()
{
	EMS->CheckSaveGameVersion(EDataLoadType::DATA_Object, EMS->CustomSaveFile(SaveFileName, EMS->GetCurrentSaveGameName()));
	EMS->GetTimerManager().SetTimerForNextTick(this, &UEMSAsyncCheck::CompleteCheck);
}

void UEMSAsyncCheck::CompleteCheck()
{
	SetReadyToDestroy();

	if (EMS->CompleteCheckSaveFile(Type))
	{
		OnCompleted.Broadcast();
		return;
	}

	OnFailed.Broadcast();
}
