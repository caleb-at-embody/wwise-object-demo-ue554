/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/Texture2D.h"

#include "ImmerseTestAppTickUpdater.generated.h"

UCLASS()
class IMMERSEAPIHELPER_API AImmerseTestAppTickUpdater : public AActor
{
    GENERATED_BODY()
    
public:
    AImmerseTestAppTickUpdater();

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestAppTickUpdater")
    UTexture2D* LoadTextureFromFile(const FString TexturePath);
    
    UFUNCTION(BlueprintCallable, Category = "ImmerseTestAppTickUpdater")
    bool ResaveAsJpeg(const FString TexturePath, FString& outFileName);
    
    UFUNCTION(BlueprintCallable, Category = "ImmerseTestAppTickUpdater")
    bool GenerateQRCodeAsJpeg(const FString StringToEncode, FString& outFileName);

protected:
    virtual void BeginPlay() override;
    UTexture2D* LoadTextureFromPath(const FString& Path);

    UPROPERTY(BlueprintReadOnly, Category = "ImmerseTestAppTickUpdater")
    UTexture2D* MyTexture;
};
