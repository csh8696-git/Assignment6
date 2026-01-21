// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class USceneComponent;
class UStaticMeshComponent;
class UAudioComponent;
class UBoxComponent;

#include "BlinkPlatform.generated.h"

UCLASS()
class ASSIGNMENT6_API ABlinkPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABlinkPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UAudioComponent* AudioComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UBoxComponent* OverlapBox;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Settings")
	float CollapsDelay = 1.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Settings")
	float RestoreDelay = 1.5f;

	FTimerHandle CollapseTimerHandle;
	FTimerHandle RestoreTimerHandle;

	bool bIsCollapsed = false;

	UFUNCTION()
	void OnOveerlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool BFromSweep,
		const FHitResult& SweepResult
	);
	void StartCollapserTimer();
	void Collapse();
	void StartRestoreTimer();
	void Restore();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
