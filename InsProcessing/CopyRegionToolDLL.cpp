#include"pch.h"
#include"CopyRegionTool.h"
#include"LicenseChecker.h"





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////CopyRegion
extern "C" DLL_API RUNTYPE CreateCopyRegionToolInstance(CopyRegionTool *& copyregiontool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	copyregiontool = new CopyRegionTool();
	//
	return res;
}

extern "C" DLL_API void DestroyCopyRegionToolInstance(CopyRegionTool *copyregiontool) {
	if (copyregiontool != nullptr) {
		delete copyregiontool;
	}
	copyregiontool = nullptr;
}



extern "C" DLL_API bool Run_Image1_Copy(CopyRegionTool *copyregiontool, ccInsImage imageinput, cv::Mat*  imagedestination,
	 int typeOutside, int grayoutside, double offset_x, double offset_y) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimagedestination = *imagedestination;
	//
	bool flag0 = copyregiontool->RunCopyRegion(matimageInput, matimagedestination, typeOutside, grayoutside, offset_x, offset_y);

	return flag0;
}

extern "C" DLL_API bool Run_Image3_Copy(CopyRegionTool *copyregiontool, ccInsImage imageinput, cv::Mat*  imagedestination,
	 int typeOutside, double* colorOutside, double offset_x, double offset_y) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimagedestination = *imagedestination;
	cv::Scalar colorOutsideScalar = { colorOutside[0],colorOutside[1],colorOutside[2] };
	//
	bool flag0 = copyregiontool->RunCopyRegion(matimageInput, matimagedestination, typeOutside, colorOutsideScalar, offset_x, offset_y);
	//
	return flag0;

}

extern "C" DLL_API bool Run_Gray_Copy(CopyRegionTool *copyregiontool, ccInsImage imageinput,
	cv::Mat*  imagedestination,int gray,  int typeOutside, int grayoutside, double offset_x, double offset_y) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimagedestination = *imagedestination;
	//
	bool flag0 = copyregiontool->RunCopyRegion(matimageInput,  gray, matimagedestination, typeOutside, grayoutside, offset_x, offset_y);
	//
	return flag0;
}

extern "C" DLL_API bool Run_Color_Copy(CopyRegionTool *copyregiontool, ccInsImage imageinput, cv::Mat*  imagedestination,
	double* color,  int typeOutside, double* colorOutside, double offset_x, double offset_y) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimagedestination = *imagedestination;
	cv::Scalar colorScalar = { color[0],color[1],color[2] };
	cv::Scalar colorOutsideScalar = { colorOutside[0],colorOutside[1],colorOutside[2] };
	//
	bool flag0 = copyregiontool->RunCopyRegion(matimageInput,  colorScalar, matimagedestination,
		 typeOutside, colorOutsideScalar, offset_x, offset_y);

	return flag0;
}






extern "C" DLL_API bool Run_Image1_Cut(CopyRegionTool *copyregiontool, ccInsImage imageinput,
	cv::Mat* outMat, int typeOutside, int grayoutside) {
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat& matimageresult = *outMat;
	//
	bool flag0 = copyregiontool->RunCutRegion(matimageInput, matimageresult, typeOutside, grayoutside);


	return flag0;

}

extern "C" DLL_API bool Run_Image3_Cut(CopyRegionTool *copyregiontool, ccInsImage imageinput,
	cv::Mat* outMat, int typeOutside, double* colorOutside) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Scalar colorOutsideScalar = { colorOutside[0],colorOutside[1],colorOutside[2] };
	//
	cv::Mat& matimageresult = *outMat;
	bool flag0 = copyregiontool->RunCutRegion(matimageInput,  matimageresult,typeOutside, colorOutsideScalar);

	return flag0;
}

extern "C" DLL_API bool Run_Gray_Cut(CopyRegionTool *copyregiontool, ccInsImage imageinput,
	int grayval, cv::Mat* outMat, int typeOutside, int grayvalOutside) {

	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	//
	cv::Mat& matimageresult = *outMat;
	bool flag0 = copyregiontool->RunCutRegion(matimageInput,  grayval,matimageresult, typeOutside, grayvalOutside);

	return flag0;
}

extern "C" DLL_API bool Run_Color_Cut(CopyRegionTool *copyregiontool, ccInsImage imageinput,
	double* color, cv::Mat* outMat, int typeOutside, double* colorOutside) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Scalar colorScalar = { color[0],color[1],color[2] };
	cv::Scalar colorOutsideScalar = { colorOutside[0],colorOutside[1],colorOutside[2] };
	//
	cv::Mat& matimageresult = *outMat;
	bool flag0 = copyregiontool->RunCutRegion(matimageInput, colorScalar,matimageresult, typeOutside, colorOutsideScalar);
	//
	return flag0;
}


