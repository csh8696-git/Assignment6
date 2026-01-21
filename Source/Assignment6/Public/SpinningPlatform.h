// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class USceneComponent;
class UStaticMeshComponent;
class UAudioComponent;

#include "SpinningPlatform.generated.h"

UCLASS()
class ASSIGNMENT6_API ASpinningPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpinningPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UAudioComponent* AudioComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|SpinSettings")
	float RotationSpeed;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
