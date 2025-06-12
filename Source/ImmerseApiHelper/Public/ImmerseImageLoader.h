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

#include "ImmerseImageLoader.generated.h"

UCLASS()
class IMMERSEAPIHELPER_API AImmerseImageLoader : public AActor
{
    GENERATED_BODY()
public:
    AImmerseImageLoader();

    UFUNCTION(BlueprintCallable, Category = "UI") 
    UTexture2D * UpdateTexture(const FString& TexturePath);
    
    UFUNCTION(BlueprintCallable, Category = "UI") 
    bool ResaveAsJpeg(const FString& TexturePath);

    UFUNCTION(BlueprintCallable, Category = "UI") 
    UTexture2D* GenerateQRCode(const FString& StringToEncode);
    
    UFUNCTION(BlueprintCallable, Category = "UI")
    bool GenerateQRCodeAsJpeg(const FString StringToEncode, FString& outFileName);
protected:
    virtual void BeginPlay() override;
    UTexture2D* LoadTextureFromPath(const FString& Path);

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UTexture2D* MyTexture;
};
