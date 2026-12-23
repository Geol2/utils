#include "Qr.hpp"

#include <ZXing/CreateBarcode.h>
#include <ZXing/WriteBarcode.h>

cv::Mat makeQr(const std::string& text) {
    auto barcode = ZXing::CreateBarcodeFromText(text,
        ZXing::CreatorOptions(ZXing::BarcodeFormat::QRCode));
    auto image = ZXing::WriteBarcodeToImage(barcode, ZXing::WriterOptions().scale(9));

    cv::Mat view(image.height(), image.width(), CV_8UC1,
                const_cast<uint8_t*>(image.data()), image.rowStride());
    
    return view.clone(); // 복사 반환
}