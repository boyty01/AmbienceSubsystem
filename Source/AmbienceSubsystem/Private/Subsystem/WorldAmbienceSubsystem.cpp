// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/WorldAmbienceSubsystem.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

void UWorldAmbienceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UWorldAmbienceSubsystem::OnWorldBeginPlay(UWorld& World)
{
	Super::OnWorldBeginPlay(World);
}

void UWorldAmbienceSubsystem::PlayAmbience(USoundBase* AmbienceSound, float Volume, float Pitch, const FName ComponentName, const float Timeout)
{
	if (!GetWorld()) return;


	// If an audio component with the same name already exists, reuse it and change the sound
	if (FAmbienceAudioComponentState* State = AmbienceAudioComponents.Find(ComponentName))
	{
		if (State->AudioComponent->IsValidLowLevel())
		{
			State->AudioComponent->SetSound(AmbienceSound);
			State->AudioComponent->SetVolumeMultiplier(Volume);
			State->AudioComponent->SetPitchMultiplier(Pitch);
			State->AudioComponent->Play();
			State->Timeout = Timeout;
		}
	}
	else
	{
		// Otherwise, spawn a new audio component
		UAudioComponent* NewAudioComponent = UGameplayStatics::SpawnSound2D(GetWorld(), AmbienceSound, Volume, Pitch);
		if (NewAudioComponent)
		{
			NewAudioComponent->Play();
			AmbienceAudioComponents.Add(ComponentName, FAmbienceAudioComponentState(ComponentName, NewAudioComponent, Timeout));
		}
	}
}

void UWorldAmbienceSubsystem::StopAmbienceByComponentName(FName ComponentName)
{
	if (FAmbienceAudioComponentState* State = AmbienceAudioComponents.Find(ComponentName))
	{
		if(State->AudioComponent->IsValidLowLevel())
		{
			State->AudioComponent->Stop();
			AmbienceAudioComponents.Remove(ComponentName);
		}
	}
}

void UWorldAmbienceSubsystem::StopAllAmbience()
{
	for (auto& Elem : AmbienceAudioComponents)
	{
		if (Elem.Value.AudioComponent->IsValidLowLevel())
		{
			Elem.Value.AudioComponent->Stop();
		}
	}
	AmbienceAudioComponents.Empty();
}

void UWorldAmbienceSubsystem::StopAmbienceByAudioComponent(UAudioComponent* AudioComponent)
{
	for (auto& Elem : AmbienceAudioComponents)
	{
		if (Elem.Value.AudioComponent == AudioComponent)
		{
			if (AudioComponent->IsValidLowLevel())
			{
				AudioComponent->Stop();
			}
			AmbienceAudioComponents.Remove(Elem.Key);
			return;
		}
	}
}

bool UWorldAmbienceSubsystem::SetAmbienceVolume(const FName ComponentToAffect, float Volume)
{
	if (FAmbienceAudioComponentState* State = AmbienceAudioComponents.Find(ComponentToAffect))
	{
		if (State->AudioComponent->IsValidLowLevel())
		{
			State->AudioComponent->SetVolumeMultiplier(Volume);
			return true;
		}
	}
	return false;
}

bool UWorldAmbienceSubsystem::SetAmbiencePitch(const FName ComponentToAffect, float Pitch)
{
	if (FAmbienceAudioComponentState* State = AmbienceAudioComponents.Find(ComponentToAffect))
	{
		if (State->AudioComponent->IsValidLowLevel())
		{
			State->AudioComponent->SetPitchMultiplier(Pitch);
			return true;
		}
	}
	return false;
}

void UWorldAmbienceSubsystem::UpdateAmbienceAudioComponents()
{
	TArray<FName> ComponentsToRemove;
	for (auto& Elem : AmbienceAudioComponents)
	{
		if (Elem.Value.AudioComponent->IsValidLowLevel())
		{
			if (!Elem.Value.AudioComponent->IsPlaying() && Elem.Value.Timeout > 0.0f)
			{
				Elem.Value.StopTime += UpdateInterval;

				if (Elem.Value.StopTime >= Elem.Value.Timeout)
				{
					Elem.Value.AudioComponent->DestroyComponent();
					ComponentsToRemove.Add(Elem.Key);
				}
			}
			else if (Elem.Value.AudioComponent->IsPlaying())
			{
				Elem.Value.StopTime = 0.0f; // reset timeout if audio is playing
			}
		}
		else
		{
			ComponentsToRemove.Add(Elem.Key); // remove invalid audio components
		}
	}
	for (const FName& ComponentName : ComponentsToRemove)
	{
		AmbienceAudioComponents.Remove(ComponentName);
	}
}


