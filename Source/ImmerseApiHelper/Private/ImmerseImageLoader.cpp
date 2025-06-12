/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "ImmerseImageLoader.h"
#include "Engine/Texture2D.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Misc/FileHelper.h"

#include "qrcodegen.h"

////////////////////////////////////////////////////////////////////////////////////////////////
AImmerseImageLoader::AImmerseImageLoader()
{
  PrimaryActorTick.bCanEverTick = true;
}

////////////////////////////////////////////////////////////////////////////////////////////////
void AImmerseImageLoader::BeginPlay()
{
    Super::BeginPlay();
}

////////////////////////////////////////////////////////////////////////////////////////////////
UTexture2D* AImmerseImageLoader::GenerateQRCode(const FString& StringToEncode)
{
    // CONVERT TEXT TO QR CODE BITMAP

    static char textToEncode_cz[4096];
#ifdef WIN32
    strcpy_s(textToEncode_cz, 4096, TCHAR_TO_ANSI(*StringToEncode));
#else
    strcpy(textToEncode_cz, TCHAR_TO_ANSI(*StringToEncode));
#endif
    auto text = textToEncode_cz;

    uint8_t qrcode[qrcodegen_BUFFER_LEN_MAX];
    uint8_t tempBuffer[qrcodegen_BUFFER_LEN_MAX];
    bool ok = qrcodegen_encodeText(text, tempBuffer, qrcode,
        qrcodegen_Ecc_HIGH, qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true);

    if (!ok)
    {
        UE_LOG(LogTemp, Warning, TEXT("[GenerateQRCode] Error generating QR code for string %s"), *StringToEncode);
        return nullptr;
    }

    // RENDER SCALED BITMAP

    int size = qrcodegen_getSize(qrcode);
    int border = 4;
    int factor = 8;

    const int64 width = (size + 2 * border) * factor;
    const int64 height = (size + 2 * border) * factor;

    uint32* bitmap_data = new uint32[width * height];

    for (int y = -border; y < size + border; y++) {
        FString s = "";
        int offset_y = (y + border) * width * factor;
        for (int x = -border; x < size + border; x++) {
            auto m = qrcodegen_getModule(qrcode, x, y);
            int offset_x = (x + border) * factor;
            auto color = m ? FColor(0, 0, 0, 255) : FColor(255, 255, 255, 255);
            uint32 pattern = color.Bits;
            for (int y2 = 0; y2 < factor; y2++)
            {
                int offset_y2 = y2 * width;
                for (int x2 = 0; x2 < factor; x2++)
                {
                    int offset_x2 = x2;
                    int offset = offset_y + offset_x + offset_y2 + offset_x2;
                    bitmap_data[offset] = pattern;
                }
            }
        }
    }

    // SAVE AS JPEG BUFFER

    IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
    TSharedPtr<IImageWrapper> JpegWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::JPEG);
    if (!JpegWrapper->SetRaw(bitmap_data, width * height * sizeof(uint32), width, height, ERGBFormat::BGRA, 8))
    {
        delete[] bitmap_data;
        return nullptr;
    }
    delete[] bitmap_data;

    auto recompressed = JpegWrapper->GetCompressed(90);
    FString Path = "/devlog/app/qr-temp.jpg";
    if (!FFileHelper::SaveArrayToFile(recompressed, *Path))
    {
        UE_LOG(LogTemp, Warning, TEXT("[ResaveAsJpeg] Failed to save as: %s"), *Path);
    }

    TArray<uint8> UncompressedBGRA;
    if (JpegWrapper->GetRaw(ERGBFormat::BGRA, 8, UncompressedBGRA))
    {
        const int32 w = JpegWrapper->GetWidth();
        const int32 h = JpegWrapper->GetHeight();

        UTexture2D* Texture = UTexture2D::CreateTransient(w, h, PF_B8G8R8A8);
        if (!Texture)
        {
            UE_LOG(LogTemp, Warning, TEXT("[GenerateQRCode] Failed to create transient texture"));
            return nullptr;
        }

        Texture->AddToRoot();

#ifndef PLATFORM_XSX
        Texture->MipGenSettings = TMGS_NoMipmaps;
#endif
        Texture->CompressionSettings = TC_VectorDisplacementmap;
        Texture->SRGB = false;

        FTexture2DMipMap& Mip = Texture->GetPlatformData()->Mips[0];
        void* TextureData = Mip.BulkData.Lock(LOCK_READ_WRITE);
        FMemory::Memcpy(TextureData, UncompressedBGRA.GetData(), UncompressedBGRA.Num());
        Mip.BulkData.Unlock();

        Texture->UpdateResource();
#ifndef WIN32
        FlushRenderingCommands();
#endif
        return Texture;
    }

    UE_LOG(LogTemp, Warning, TEXT("[GenerateQRCode] Failed to create transient texture"));
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////
bool AImmerseImageLoader::GenerateQRCodeAsJpeg(const FString StringToEncode, FString& outFileName)
{
    // CONVERT TEXT TO QR CODE BITMAP

    static char textToEncode_cz[4096];
#ifdef WIN32
    strcpy_s(textToEncode_cz, 4096, TCHAR_TO_ANSI(*StringToEncode));
#else
    strcpy(textToEncode_cz, TCHAR_TO_ANSI(*StringToEncode));
#endif
    auto text = textToEncode_cz;

    uint8_t qrcode[qrcodegen_BUFFER_LEN_MAX];
    uint8_t tempBuffer[qrcodegen_BUFFER_LEN_MAX];
    bool ok = qrcodegen_encodeText(text, tempBuffer, qrcode,
        qrcodegen_Ecc_HIGH, qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true);

    if (!ok)
    {
        UE_LOG(LogTemp, Error, TEXT("[GenerateQRCode] Error generating QR code for string %s"), *StringToEncode);
        return false;
    }

    // RENDER SCALED BITMAP

    int size = qrcodegen_getSize(qrcode);
    int border = 4;
    int factor = 8;

    const int64 width = (size + 2 * border) * factor;
    const int64 height = (size + 2 * border) * factor;

    uint32* bitmap_data = new uint32[width * height];

    for (int y = -border; y < size + border; y++) {
        FString s = "";
        int offset_y = (y + border) * width * factor;
        for (int x = -border; x < size + border; x++) {
            auto m = qrcodegen_getModule(qrcode, x, y);
            int offset_x = (x + border) * factor;
            auto color = m ? FColor(0, 0, 0, 255) : FColor(255, 255, 255, 255);
            uint32 pattern = color.Bits;
            for (int y2 = 0; y2 < factor; y2++)
            {
                int offset_y2 = y2 * width;
                for (int x2 = 0; x2 < factor; x2++)
                {
                    int offset_x2 = x2;
                    int offset = offset_y + offset_x + offset_y2 + offset_x2;
                    bitmap_data[offset] = pattern;
                }
            }
        }
    }

    // SAVE AS JPEG BUFFER
    IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
    TSharedPtr<IImageWrapper> JpegWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::JPEG);
    if (!JpegWrapper->SetRaw(bitmap_data, width * height * sizeof(uint32), width, height, ERGBFormat::BGRA, 8))
    {
        UE_LOG(LogTemp, Error, TEXT("[ResaveAsJpeg] Unable to set bitmap data"));
        delete[] bitmap_data;
        return false;
    }
    delete[] bitmap_data;

    auto recompressed = JpegWrapper->GetCompressed(90);
#if PLATFORM_PS5
    // For development purposes only.
    // Replace with /download0 if used in production
    outFileName = "/devlog/app/qr-temp.jpg";
#else
    outFileName = "qr-temp.jpg";
#endif

    if (!FFileHelper::SaveArrayToFile(recompressed, *outFileName))
    {
        UE_LOG(LogTemp, Error, TEXT("[ResaveAsJpeg] Failed to save as: %s"), *outFileName);
        outFileName = "";
        return false;
    }

    UE_LOG(LogTemp, Verbose, TEXT("[ResaveAsJpeg] QR code saved as %s"), *outFileName);
    return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////
bool AImmerseImageLoader::ResaveAsJpeg(const FString& Path)
{
    IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
    TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::PNG);

    TArray<uint8> RawFileData;
    if (!FFileHelper::LoadFileToArray(RawFileData, *Path))
    {
        return false;
    }

    if (!ImageWrapper->SetCompressed(RawFileData.GetData(), RawFileData.Num()))
    {
        return false;
    }

    TArray<uint8> UncompressedBGRA;
    if (!ImageWrapper->GetRaw(ERGBFormat::BGRA, 8, UncompressedBGRA))
    {
        return false;
    }

    TSharedPtr<IImageWrapper> OutputWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::JPEG);
    if (!OutputWrapper->SetRaw(UncompressedBGRA.GetData(), UncompressedBGRA.Num(), ImageWrapper->GetWidth(), ImageWrapper->GetHeight(), ERGBFormat::BGRA, 8))
    {
        return false;
    }

    auto recompressed = OutputWrapper->GetCompressed(90);
    auto output_filename = Path + ".resaved.jpg";
    if (!FFileHelper::SaveArrayToFile(recompressed, *output_filename))
    {
        UE_LOG(LogTemp, Warning, TEXT("[ResaveAsJpeg] Failed to save as: %s"), *Path);
        return false;
    }

    UE_LOG(LogTemp, Warning, TEXT("[ResaveAsJpeg] Saved as: %s"), *Path);

    return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////
UTexture2D* AImmerseImageLoader::LoadTextureFromPath(const FString& Path)
{
    IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(TEXT("ImageWrapper"));
    TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(EImageFormat::PNG);

    TArray<uint8> RawFileData;
    if (!FFileHelper::LoadFileToArray(RawFileData, *Path))
    {
        UE_LOG(LogTemp, Warning, TEXT("[LoadTextureFromPath] Failed to load file: %s"), *Path);
        return nullptr;
    }

    if (ImageWrapper.IsValid() && ImageWrapper->SetCompressed(RawFileData.GetData(), RawFileData.Num()))
    {
        TArray<uint8> UncompressedBGRA;
        if (ImageWrapper->GetRaw(ERGBFormat::BGRA, 8, UncompressedBGRA))
        {
            const int32 w = ImageWrapper->GetWidth();
            const int32 h = ImageWrapper->GetHeight();

            UTexture2D* Texture = UTexture2D::CreateTransient(w, h, PF_B8G8R8A8);
            if (!Texture)
            {
                UE_LOG(LogTemp, Warning, TEXT("[LoadTextureFromPath] Failed to create transient texture"));
                return nullptr;
            }

#ifndef PLATFORM_XSX
            Texture->MipGenSettings = TMGS_NoMipmaps;
#endif
            Texture->SRGB = true;

            FTexture2DMipMap& Mip = Texture->GetPlatformData()->Mips[0];
            void* TextureData = Mip.BulkData.Lock(LOCK_READ_WRITE);
            FMemory::Memcpy(TextureData, UncompressedBGRA.GetData(), UncompressedBGRA.Num());
            Mip.BulkData.Unlock();

            Texture->UpdateResource();

            return Texture;
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("[LoadTextureFromPath] Failed to decode image: %s"), *Path);
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////
UTexture2D* AImmerseImageLoader::UpdateTexture(const FString& TexturePath) {
  MyTexture = LoadTextureFromPath(TexturePath);
  return MyTexture;
}
