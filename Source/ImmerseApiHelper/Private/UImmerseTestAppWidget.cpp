/*
  ==============================================================================

   Copyright (c) 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "UImmerseTestAppWidget.h"
#include "ImmerseApiHelperBase.h"
#include "UImmerseTestUtilities.h"
#include "Wwise/EmbodyVRImmerse_WwiseUE.h"
#include "Slate/SlateBrushAsset.h"
#include "Styling/CoreStyle.h"
#include "Rendering/DrawElements.h"

#include "ImmerseTypesReflection_generated.h"

#pragma warning(push)
#pragma warning(disable : 4996)

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // if (!HeadsetCombo) return;
    // HeadsetCombo->OnSelectionChanged.AddDynamic(this, &UImmerseTestAppWidget::HandleComboBoxSelectionChanged);

    PopulateStoreSelectionCombo();
    PopulateSpatialAudioCombo();
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PreviousHeadsetSelection()
{
    if (!HeadsetCombo)
    {
        return;
    }

    HeadsetCombo->SetSelectedIndex(HeadsetCombo->GetSelectedIndex() - 1);
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::NextHeadsetSelection()
{
    if (!HeadsetCombo)
    {
        return;
    }

    HeadsetCombo->SetSelectedIndex(HeadsetCombo->GetSelectedIndex() + 1);
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PopulateHeadsetCombo()
{
    if (!HeadsetCombo) return;

    const SImmerseHeadsetModel* headsets;
    size_t num_headsets;
    EmbodyVRImmerse_WwiseUE::GetHeadsetList(&headsets, &num_headsets);

    HeadsetCombo->ClearOptions();
    for (size_t i = 0; i < num_headsets; i++)
    {
        HeadsetCombo->AddOption(headsets[i].mHeadsetName);
    }

    if (num_headsets == 0)
    {
        HeadsetCombo->AddOption("Enumeration did not work.");
    }
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PopulateSpatialAudioCombo()
{
    if (!SpatialAudioModeCombo) return;

    // TODO: Generate automatically
    SpatialAudioModeCombo->ClearOptions();
    SpatialAudioModeCombo->AddOption("IMMERSE_STEREODOWNMIX");
    SpatialAudioModeCombo->AddOption("IMMERSE_PERSONALIZED");
    SpatialAudioModeCombo->AddOption("IMMERSE_UNIVERSAL");
    SpatialAudioModeCombo->SetSelectedIndex(0);
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PreviousSpatialAudioSelection()
{
    if (!SpatialAudioModeCombo) return;
    SpatialAudioModeCombo->SetSelectedIndex(SpatialAudioModeCombo->GetSelectedIndex() - 1);
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::NextSpatialAudioSelection()
{
    if (!SpatialAudioModeCombo) return;
    SpatialAudioModeCombo->SetSelectedIndex(SpatialAudioModeCombo->GetSelectedIndex() + 1);
}

////////////////////////////////////////////////////////////////
bool UImmerseTestAppWidget::GetSelectedSpatialAudioSelection(FString& modeAsString)
{
    if (!SpatialAudioModeCombo) return false;
    modeAsString = SpatialAudioModeCombo->GetSelectedOption();
    return true;
}

////////////////////////////////////////////////////////////////
bool UImmerseTestAppWidget::GetSelectedHeadset(FString& idAsString)
{
    idAsString = "";

    if (!HeadsetCombo) return false;

    auto option = HeadsetCombo->GetSelectedOption();

    if (option.IsEmpty()) return false;
    if (option.Compare("N/A") == 0) return false;

    const SImmerseHeadsetModel* headsets;
    size_t num_headsets;
    EmbodyVRImmerse_WwiseUE::GetHeadsetList(&headsets, &num_headsets);

    for (int a = 0; a < num_headsets; a++)
    {
        if (option.Compare(headsets[a].mHeadsetName) == 0)
        {
            idAsString = FString::Printf(TEXT("%llu"), headsets[a].mHeadsetId);
            return true;
        }
    }

    return false;
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PopulateStoreSelectionCombo()
{
    if (!StoreSelectionCombo) return;

    // TODO: Generate automatically
    StoreSelectionCombo->AddOption("IMMERSE_COMMERCE_STORE_SONY");
    StoreSelectionCombo->AddOption("IMMERSE_COMMERCE_STORE_MICROSOFT");
    StoreSelectionCombo->AddOption("IMMERSE_COMMERCE_STORE_EMBODY");
    StoreSelectionCombo->AddOption("IMMERSE_COMMERCE_STORE_BATTLENET");
    StoreSelectionCombo->AddOption("IMMERSE_COMMERCE_STORE_STEAM");

#if PLATFORM_PS5
    StoreSelectionCombo->SetSelectedIndex(0);
#elif (defined(PLATFORM_XSX) && PLATFORM_XSX) || (defined(PLATFORM_WINGDK) && PLATFORM_WINGDK)
    StoreSelectionCombo->SetSelectedIndex(1);
#elif (defined(_WIN32) || defined(PLATFORM_WINDOWS))
    StoreSelectionCombo->SetSelectedIndex(2);
#else
    StoreSelectionCombo->AddOption("Error: No store available!");
#endif
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::PreviousStoreSelection()
{
    if (StoreSelectionComboLocked) return;
    if (!StoreSelectionCombo) return;
    StoreSelectionCombo->SetSelectedIndex(StoreSelectionCombo->GetSelectedIndex() - 1);
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::NextStoreSelection()
{
    if (StoreSelectionComboLocked) return;
    if (!StoreSelectionCombo) return;
    StoreSelectionCombo->SetSelectedIndex(StoreSelectionCombo->GetSelectedIndex() + 1);
}

////////////////////////////////////////////////////////////////
bool UImmerseTestAppWidget::GetStoreSelectionAsInt(int& output)
{
    IMMERSE_COMMERCE_STORE mStore;
    std::string immerseCommerceStoreString(TCHAR_TO_UTF8(*StoreSelectionCombo->GetSelectedOption()));
    if (!to_IMMERSE_COMMERCE_STORE(immerseCommerceStoreString.c_str(), mStore))
    {
        return false;
    }
    output = mStore;
    return true;
}

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::LockStoreSelectionCombo(bool locked)
{
    StoreSelectionComboLocked = locked;
    StoreSelectionCombo->SetIsEnabled(!locked);
}

////////////////////////////////////////////////////////////////
FString UImmerseTestAppWidget::GetSelectedStore()
{
    return StoreSelectionCombo->GetSelectedOption();
}

////////////////////////////////////////////////////////////////
void ImmerseAsyncCallback_Test(const SImmerseApiStatus* inDataStatus, void* inUserData)
{
    if (inDataStatus)
    {
        auto str = to_wstring(inDataStatus->mStatus);
        UE_LOG(LogTemp, Log, TEXT("ImmerseAsyncCallback_Test %s"), str);
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("ImmerseAsyncCallback_Test inDataStatus is NULL"));
    }
}

bool done = false;

////////////////////////////////////////////////////////////////
void UImmerseTestAppWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (!done)
    {
        done = EmbodyVRImmerse_WwiseUE::InitializeImmerse(StaticInit.GetImmerseDllPath(), "", ImmerseAsyncCallback_Test, nullptr);
        UE_LOG(LogTemp, Error, TEXT("**** NativeTick %d"), done);
    }
}

////////////////////////////////////////////////////////////////
/*
void UImmerseTestAppWidget::DrawField
(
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
)
const
{
    FText label = FText::FromString(field.name.c_str());
    FText value = FText::FromString(field.value.c_str());
    auto* font = GEngine->GetMediumFont();

    FVector2D value_pos = position;
    value_pos.X = 300.f;

    auto shifted = position;
    shifted.X += level * 20.f;

    FVector2D CanvasSize = AllottedGeometry.GetLocalSize();
    auto XOffset = CanvasSize.X / 2;

    LayerId += 1;
    FSlateDrawElement::MakeText(
        OutDrawElements,
        LayerId,
        AllottedGeometry.ToPaintGeometry(shifted + FVector2D(XOffset, 0), FVector2D(1, 1)),
        label,
        FontInfo,
        ESlateDrawEffect::None,
        FLinearColor::White
    );

    LayerId += 1;
    FSlateDrawElement::MakeText(
        OutDrawElements,
        LayerId,
        AllottedGeometry.ToPaintGeometry(value_pos + FVector2D(XOffset, 0), FVector2D(1, 1)),
        value,
        FontInfo,
        ESlateDrawEffect::None,
        FLinearColor::White
    );

    // LayerId += 1;
    position.Y += 16.0f;

    for (const auto& fld : field.nested_values)
    {
        DrawField(
            position, fld, level + 1,
            FontInfo,
            Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled
        );
    }
}
*/

////////////////////////////////////////////////////////////////
int32 UImmerseTestAppWidget::NativePaint(
    const FPaintArgs& Args, 
    const FGeometry& AllottedGeometry,
    const FSlateRect& MyCullingRect, 
    FSlateWindowElementList& OutDrawElements,
    int32 LayerId, 
    const FWidgetStyle& InWidgetStyle, 
    bool bParentEnabled) 
const
{
    if (!ReflectionDisplayEnabled)
    {
        return LayerId;
    }

    /*

    FSlateFontInfo FontInfo = FCoreStyle::Get().GetFontStyle("NormalFont");
    FontInfo.Size = 10;

    FCriticalSection* mutex;
    auto Manager = UImmerseTestUtilities::GetInstance();
    mutex = Manager->GetCriticalSection();
    if (!mutex)
    {
        return LayerId;
    }
    FScopeLock Lock(mutex);

    int32 l = LayerId;

    FVector2D ScreenPosition(50.f, 50.f);
    auto& r = Manager->GetReflectedRawUiData();

    FVector2D CanvasSize = AllottedGeometry.GetLocalSize();
    auto XOffset = CanvasSize.X / 2;

    FVector2D RectPos = FVector2D(XOffset, 0);
    FVector2D RectSize = FVector2D(XOffset, CanvasSize.Y);
    FPaintGeometry PaintGeo = AllottedGeometry.ToPaintGeometry(RectPos, RectSize);

    // Semi-transparent color
    // FLinearColor RectColor = FLinearColor::Gray.CopyWithNewOpacity(0.5f); // Black, 50% transparent
    FLinearColor RectColor(0.1, 0.15, 0.2, 0.8); // Black, 50% transparent

    // Use a white brush (Unreal's default invisible brush for solid colors)
    const FSlateBrush* Brush = FCoreStyle::Get().GetBrush("WhiteBrush");

    FSlateDrawElement::MakeBox(
        OutDrawElements,
        LayerId,
        PaintGeo,
        Brush,
        ESlateDrawEffect::None,
        RectColor
    );

    DrawField
    (
        ScreenPosition, r, 0,
        FontInfo,
        Args, AllottedGeometry, MyCullingRect, OutDrawElements, l, InWidgetStyle, bParentEnabled
    );

    return l + 2;
    */

    return LayerId;
}

#pragma warning(pop)