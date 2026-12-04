// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KeyPuzzleManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPuzzleSolved);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPuzzleFailed);

UCLASS()
class XRGAME_2026_API AKeyPuzzleManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AKeyPuzzleManager();

	UFUNCTION(BlueprintCallable)
	void NotifyKeyPlaced(int32 SocketIndex, int32 KeyID);

	UFUNCTION(BlueprintCallable)
	void NotifyKeyRemoved(int32 SocketIndex);

	UPROPERTY(BlueprintAssignable)
	FOnPuzzleSolved OnPuzzleSolved;

	UPROPERTY(BlueprintAssignable)
	FOnPuzzleFailed OnPuzzleFailed;

protected:
	virtual void BeginPlay() override;

	void GenerateNewSolution();
	bool IsSolved() const;

	UPROPERTY(EditAnywhere)
	int32 NumSockets = 3;

	UPROPERTY(VisibleAnywhere)
	TArray<int32> Solution;

	UPROPERTY(VisibleAnywhere)
	TArray<int32> Placed; //-1 means empty

};
