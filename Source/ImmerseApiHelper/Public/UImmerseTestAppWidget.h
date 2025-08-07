/*
  ==============================================================================

   Copyright (c) 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ComboBoxString.h"
#include "ImmerseTypesReflection_generated.h"
#include "UImmerseTestAppWidget.generated.h"

UCLASS()
class IMMERSEAPIHELPER_API UImmerseTestAppWidget : public UUserWidget
{
    GENERATED_BODY()
    
public:
    virtual void NativeConstruct() override;

    ////

    UFUNCTION(BlueprintCallable, Category = "ImmerseHpeqComboBox")
    void PopulateHeadsetCombo();

    UFUNCTION(BlueprintCallable, Category = "ImmerseHpeqComboBox")
    void PreviousHeadsetSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseHpeqComboBox")
    void NextHeadsetSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseHpeqComboBox")
    bool GetSelectedHeadset(FString& idAsString);

    ////

    UFUNCTION(BlueprintCallable, Category = "ImmerseStoreSelectionComboBox")
    void PreviousStoreSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseStoreSelectionComboBox")
    void NextStoreSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseStoreSelectionComboBox")
    bool GetStoreSelectionAsInt(int& store);

    UFUNCTION(BlueprintCallable, Category = "ImmerseStoreSelectionComboBox")
    void LockStoreSelectionCombo(bool locked);

    UFUNCTION(BlueprintCallable, Category = "ImmerseStoreSelectionComboBox")
    FString GetSelectedStore();

    ////

    UFUNCTION(BlueprintCallable, Category = "ImmerseSpatialAudioComboBox")
    void PopulateSpatialAudioCombo();

    UFUNCTION(BlueprintCallable, Category = "ImmerseSpatialAudioComboBox")
    void PreviousSpatialAudioSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseSpatialAudioComboBox")
    void NextSpatialAudioSelection();

    UFUNCTION(BlueprintCallable, Category = "ImmerseSpatialAudioComboBox")
    bool GetSelectedSpatialAudioSelection(FString& modeAsString);

    ////

    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    ////

    UFUNCTION(BlueprintCallable, Category = "ImmerseDataReflection")
    void ToggleReflectionDisplay() {
        ReflectionDisplayEnabled = !ReflectionDisplayEnabled;
    }

    /*
    void DrawField(
        FVector2D& position, 
        const SINGLE_FIELD& field, 
        int level,
        const FSlateFontInfo& FontInfo,
        const FPaintArgs& Args,
        const FGeometry& AllottedGeometry,
        const FSlateRect& MyCullingRect,
        FSlateWindowElementList& OutDrawElements,
        int32 LayerId,
        const FWidgetStyle& InWidgetStyle,
        bool bParentEnabled
    ) const;
    */

    virtual int32 NativePaint(
        const FPaintArgs& Args, 
        const FGeometry& AllottedGeometry,
        const FSlateRect& MyCullingRect, 
        FSlateWindowElementList& OutDrawElements,
        int32 LayerId, 
        const FWidgetStyle& InWidgetStyle, 
        bool bParentEnabled
    ) const override;

private:
    void PopulateStoreSelectionCombo();

protected:
    UPROPERTY(meta = (BindWidget))
    UComboBoxString* HeadsetCombo;

    UPROPERTY(meta = (BindWidget))
    UComboBoxString* StoreSelectionCombo;

    UPROPERTY(meta = (BindWidget))
    UComboBoxString* SpatialAudioModeCombo;

    bool ReflectionDisplayEnabled = false;
    bool StoreSelectionComboLocked = false;
};
