#include"pch.h"
#include"IlluminationCorrector.h"
#include"LicenseChecker.h"


///////////////////////////////////////////////////////////////////////////////¡¾1¡¿
extern "C" DLL_API  RUNTYPE CreateIlluminationCorrectorInstance(illuminationCorrectorTool *& illuminationcorrectorTooltool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	illuminationcorrectorTooltool = new illuminationCorrectorTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyIlluminationCorrectorInstance(illuminationCorrectorTool *illuminationcorrectorTooltool) {
	if (illuminationcorrectorTooltool != NULL)
		delete illuminationcorrectorTooltool;
}





extern "C" DLL_API  bool ImageProjectionCorrection(illuminationCorrectorTool *illuminationcorrectorTooltool, ccInsImage imageInput, cv::Mat* outMat, int GrayvalStandard) {

	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat& matimageresult = *outMat;
	bool flag0 = illuminationcorrectorTooltool->ImageProjectionCorrection(matimageInput, matimageresult, GrayvalStandard);

	return flag0;

}




extern "C" DLL_API  bool ImageProjectionCorrection_subsection(illuminationCorrectorTool *illuminationcorrectorTooltool, ccInsImage imageInput, cv::Mat* outMat, int NumofPart, int GrayvalStandard) {
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	cv::Mat& matimageresult = *outMat;
	//
	matimageresult = cv::Mat(matimageInput.size(), matimageInput.type());
	//
	if (NumofPart <= 1) {
		bool flag0 = illuminationcorrectorTooltool->ImageProjectionCorrection(matimageInput, matimageresult, GrayvalStandard);
		return true;
	}
	else {
		int height = matimageInput.rows;
		int rowsofPart;
		if (NumofPart >= height) {
			rowsofPart = 1;
		}
		else {
			rowsofPart = height / NumofPart;
		}
		for (int i = 0; i < height; i += rowsofPart) {
			cv::Rect rect(0, i, matimageInput.cols, min(height - i, rowsofPart));
			cv::Mat cut = matimageInput(rect);
			//
			cv::Mat cutressult;
			illuminationcorrectorTooltool->ImageProjectionCorrection_part(cut, cutressult, GrayvalStandard);
			//
			cutressult.copyTo(matimageresult(rect));
		}
	}


	return true;

}





extern "C" DLL_API  double CountImageMean(illuminationCorrectorTool *assistTools, ccInsImage imageInput) {
	cv::Mat matimageInput = transMyImagetoMat(imageInput);
	double mean = assistTools->CountImageMean(matimageInput);
	return mean;
}






