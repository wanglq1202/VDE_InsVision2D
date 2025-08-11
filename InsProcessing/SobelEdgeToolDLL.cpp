#include"pch.h"
#include"SobelEdgeTool.h"
#include"LicenseChecker.h"





//////////////////////////////////////////////////////////////////////////////////////////////¡¾3¡¿Sobel
extern "C" DLL_API RUNTYPE CreateSobelEdgeInstance(SobelEdgeTool *& sobeledgetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	sobeledgetool = new SobelEdgeTool();
	//
	return res;
}

extern "C" DLL_API void DestroySobelEdgeInstance(SobelEdgeTool *sobeledgetool) {
	if (sobeledgetool != nullptr) {
		delete sobeledgetool;
	}
	sobeledgetool = nullptr;
}

extern "C" DLL_API bool SetImageSobelEdge(SobelEdgeTool *sobeledgetool, unsigned char * data, int width, int height, int stride, int channels) {

	if (channels == 1) {
		sobeledgetool->ImageInput = cv::Mat(height, width, CV_8UC1, data, stride);
		//sobeledgetool->ImageMaskCut = cv::Mat::ones(height, width, CV_8UC1);

		return true;
	}
	else if (channels == 3) {
		sobeledgetool->ImageInput = cv::Mat(height, width, CV_8UC3, data, stride);
		//sobeledgetool->ImageMaskCut = cv::Mat::ones(height, width, CV_8UC1);

		return true;
	}
}



//
extern "C" DLL_API bool RunSobel(SobelEdgeTool * sobeledgetool, cv::Mat* outEdgeMagnitudeImage, cv::Mat* outEdgeAngleImage,
	cv::Mat* outFinalMagnitudeImage) {
	auto& EdgeMagnitudeImage = *outEdgeMagnitudeImage;
	auto& EdgeAngleImage = *outEdgeAngleImage;
	auto& FinalMagnitudeImage = *outFinalMagnitudeImage;


	bool flag = sobeledgetool->RunSobel(EdgeMagnitudeImage, EdgeAngleImage);


	flag = sobeledgetool->RunAfterSobel(EdgeMagnitudeImage, FinalMagnitudeImage);


	return flag;
}


extern "C" DLL_API bool SetSobelEdgeParameters(SobelEdgeTool * sobeledgetool, ParamNamesSobel paramname) {
	bool flag = sobeledgetool->SetParameters(paramname);
	return flag;
}






