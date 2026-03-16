// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WorldAmbienceSubsystem.generated.h"


USTRUCT(BlueprintType)
struct FAmbienceAudioComponentState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Ambience")
	FName Name;

	UPROPERTY(BlueprintReadWrite, Category="Ambience")
	TObjectPtr<UAudioComponent> AudioComponent;
	
	// Minimum time in seconds that the component should be kept alive after it has stopped playing. This is to prevent memory leaks from unused audio components.
	// If the component is not playing any sound and has been stopped for longer than this time, it will be destroyed on the next update cycle.
	UPROPERTY(BlueprintReadWrite, Category="Ambience")
	float Timeout{ 0.0f };

	// How long the component has been stopped for. This is used to determine when to destroy the component if it is not playing any sound.
	UPROPERTY(BlueprintReadOnly, Category = "Ambience")
	float StopTime{ 0.0f };

	FAmbienceAudioComponentState() 
		: Name(FName("NewAmbienceComponent")), AudioComponent(nullptr), Timeout(0.0f) 
	{}

	FAmbienceAudioComponentState(FName InName, TObjectPtr<UAudioComponent> InAudioComponent, float InTimeout = 0.0f)
		: Name(InName), AudioComponent(InAudioComponent), Timeout(InTimeout) 
	{} 

	bool operator == (const FAmbienceAudioComponentState& Other) const
	{
		return Name == Other.Name;
	}

	bool operator != (const FAmbienceAudioComponentState& Other) const
	{
		return !(AudioComponent == Other.AudioComponent);
	}
};

/**
 * 
 */
UCLASS()
class AMBIENCESUBSYSTEM_API UWorldAmbienceSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void OnWorldBeginPlay(UWorld& World) override;

	// Play an ambience sound with the specified parameters. If an audio component with the same name already exists, it will be reused and the sound will be changed to the new one. Otherwise, a new audio component will be spawned.
	UFUNCTION(BlueprintCallable, Category = "AmbienceSubsystem")
	void PlayAmbience(class USoundBase* AmbienceSound, float Volume = 1.0f, float Pitch = 1.0f, const FName ComponentName = "NewComponent", const float Timeout = 0.0f);

	UFUNCTION(BlueprintCallable, Category = "AmbienceSubsystem")
	void StopAmbienceByComponentName(FName ComponentName);

	UFUNCTION(BlueprintCallable, Category="AmbienceSubsystem")
	void StopAllAmbience();

	UFUNCTION(BlueprintCallable, Category="AmbienceSubsystem")
	void StopAmbienceByAudioComponent(UAudioComponent* AudioComponent);

	UFUNCTION(BlueprintCallable, Category = "AmbienceSubsystem")
	bool SetAmbienceVolume(const FName ComponentToAffect, float Volume);

	UFUNCTION(BlueprintCallable, Category = "AmbienceSubsystem")
	bool SetAmbiencePitch(const FName ComponentToAffect, float Pitch);

	UFUNCTION(BlueprintCallable, Category = "AmbienceSubsystem")
	void UpdateAmbienceAudioComponents();


	UPROPERTY()
	TObjectPtr<UAudioComponent> AmbienceAudioComponent;

	UPROPERTY()
	TMap<FName, FAmbienceAudioComponentState> AmbienceAudioComponents;

private:

	float UpdateInterval{ 1.0f };


};
