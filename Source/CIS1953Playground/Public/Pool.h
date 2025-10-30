// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pool.generated.h"

UCLASS()
class CIS1953PLAYGROUND_API APool : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APool();

  UFUNCTION(BlueprintCallable)
  void SpawnActorFromPool();

  UFUNCTION(BlueprintCallable)
  void ReleaseActorFromPool();

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool")
  TSubclassOf<AActor> ActorToSpawn;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool")
  int Capacity;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pool")
  TArray<AActor*> Pool;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pool")
  TArray<bool> ActiveTracker;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
