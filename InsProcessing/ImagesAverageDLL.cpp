#include"pch.h"
#include"ImagesAverage.h"
#include"LicenseChecker.h"


#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif





extern "C" DLL_API  RUNTYPE CreateImagesAverageToolInstance(ImagesAverageTool*& imagesaveragetool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	imagesaveragetool = new ImagesAverageTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyImagesAverageToolInstance(ImagesAverageTool* imagesaveragetool) {
	if (imagesaveragetool != nullptr) {
		delete imagesaveragetool;
	}
	imagesaveragetool = nullptr;
}



extern "C" DLL_API  void Clearimage_ImagesAverageTool(ImagesAverageTool* imagesaveragetool) {
	imagesaveragetool->ClearImages();
}




//////////////////////////////////////////////[8grey/16grey]


extern "C" DLL_API  int Addimage_Ellipse(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput,ccInsEllipse ellipse) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	int flag = imagesaveragetool->Addimage(matimageInput, InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation));
	return flag;
}



extern "C" DLL_API  int Addimage_Polygon(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsPolygon polygon) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	int flag =  imagesaveragetool->Addimage(matimageInput, Polygons);
	return flag;
}


extern "C" DLL_API  int Addimage_Rectangle(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsRectangle rectangle) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	int flag = imagesaveragetool->Addimage(matimageInput, InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height));
	return flag;
}



extern "C" DLL_API  int Addimage_EllipticalAnnulusSection(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsEllipticalAnnulusSection ellipsearc) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	int flag =  imagesaveragetool->Addimage(matimageInput, InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan));
	return flag;
}


extern "C" DLL_API  int Addimage_Void(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	int flag = imagesaveragetool->Addimage(matimageInput);
	return flag;
}



extern "C" DLL_API  int LoadResult_ImagesAverageTool_StandartDeviation(ImagesAverageTool* imagesaveragetool, ccInsImage ImageAverage, ccInsImage ImageStandartDeviation, int InputImagesnum_) {
	cv::Mat matImageAverage = transMyImagetoMat(ImageAverage);
	cv::Mat matImageStandartDeviation = transMyImagetoMat(ImageStandartDeviation);
	//
	return imagesaveragetool->LoadResult(matImageAverage, matImageStandartDeviation, InputImagesnum_);
}



extern "C" DLL_API  int LoadResult_ImagesAverageTool(ImagesAverageTool* imagesaveragetool, ccInsImage ImageAverage, int InputImagesnum_) {
	cv::Mat matImageAverage = transMyImagetoMat(ImageAverage);
	//
	return imagesaveragetool->LoadResult(matImageAverage,  InputImagesnum_);
}


extern "C" DLL_API  int Run_ImagesAverageTool(ImagesAverageTool* imagesaveragetool, cv::Mat* imageresult) {
	//
	cv::Mat& matimageresult = *imageresult;
	//
	if (imagesaveragetool->Run()) {
		matimageresult = imagesaveragetool->ImageAverage;
		return true;
	}
	else {
		return false;
	}
}


extern "C" DLL_API  int Run_ImagesAverageTool_StandartDeviation(ImagesAverageTool* imagesaveragetool, cv::Mat* imageresultaverage, cv::Mat* imageresultStandartDeviation) {
	//
	cv::Mat& matimageresultaverage = *imageresultaverage;
	cv::Mat& matimageresultStandartDeviation = *imageresultStandartDeviation;
	//
		//
	if (imagesaveragetool->Run_StandartDeviation()) {
		matimageresultaverage = imagesaveragetool->ImageAverage;
		matimageresultStandartDeviation = imagesaveragetool->ImageStandartDeviation;
		return true;
	}
	else {
		return false;
	}
}







//////////////////////////////////////////////[16range]


extern "C" DLL_API  int Addimage_Ellipse_16range(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsImage imageinputmask, ccInsEllipse ellipse) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imageinputmask);

	int flag = imagesaveragetool->Addimage_16range(matimageInput, matimageMask,InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation));
	return flag;
}



extern "C" DLL_API  int Addimage_Polygon_16range(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsImage imageinputmask, ccInsPolygon polygon) {
	InsPolygon Polygons;
	int num = polygon.NumPoints;
	for (int i = 0; i < num; i++) {
		Polygons.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	//
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imageinputmask);

	int flag = imagesaveragetool->Addimage_16range(matimageInput, matimageMask, Polygons);
	return flag;
}


extern "C" DLL_API  int Addimage_Rectangle_16range(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsImage imageinputmask, ccInsRectangle rectangle) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imageinputmask);

	int flag = imagesaveragetool->Addimage_16range(matimageInput, matimageMask,InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height));
	return flag;
}



extern "C" DLL_API  int Addimage_EllipticalAnnulusSection_16range(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput, ccInsImage imageinputmask, ccInsEllipticalAnnulusSection ellipsearc) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imageinputmask);

	int flag = imagesaveragetool->Addimage_16range(matimageInput, matimageMask, InsEllipticalAnnulusSection(ellipsearc.CenterX, ellipsearc.CenterY, ellipsearc.RadiusX, ellipsearc.RadiusY, ellipsearc.RadiusSpan, ellipsearc.Rotation, ellipsearc.AngleStart, ellipsearc.AngleSpan));
	return flag;
}


extern "C" DLL_API  int Addimage_Void_16range(ImagesAverageTool* imagesaveragetool, ccInsImage imageinput,ccInsImage imageinputmask ) {
	cv::Mat matimageInput = transMyImagetoMat(imageinput);
	cv::Mat matimageMask = transMyImagetoMat(imageinputmask);

	int flag = imagesaveragetool->Addimage_16range(matimageInput, matimageMask);
	return flag;
}



extern "C" DLL_API  int LoadResult_ImagesAverageTool_StandartDeviation_16range(ImagesAverageTool* imagesaveragetool, ccInsImage ImageAverage, ccInsImage ImageStandartDeviation, ccInsImage ImageMask, ccInsImage ImageValidCount, int InputImagesnum_) {
	cv::Mat matImageAverage = transMyImagetoMat(ImageAverage);
	cv::Mat matImageStandartDeviation = transMyImagetoMat(ImageStandartDeviation);
	cv::Mat matImageValidCount = transMyImagetoMat(ImageValidCount);
	cv::Mat matImageMask = transMyImagetoMat(ImageMask);

	//
	return imagesaveragetool->LoadResult_16range(matImageAverage, matImageStandartDeviation, matImageMask,matImageValidCount, InputImagesnum_);
}



extern "C" DLL_API  int LoadResult_ImagesAverageTool_16range(ImagesAverageTool* imagesaveragetool, ccInsImage ImageAverage, ccInsImage ImageMask, ccInsImage ImageValidCount,  int InputImagesnum_) {
	cv::Mat matImageAverage = transMyImagetoMat(ImageAverage);
	cv::Mat matImageValidCount = transMyImagetoMat(ImageValidCount);
	cv::Mat matImageMask = transMyImagetoMat(ImageMask);

	//
	return imagesaveragetool->LoadResult_16range(matImageAverage, matImageMask, matImageValidCount, InputImagesnum_);
}


extern "C" DLL_API  int Run_ImagesAverageTool_16range(ImagesAverageTool* imagesaveragetool, cv::Mat* imageresult, cv::Mat* imagemaskresult, cv::Mat* imagevalidcount) {
	//
	cv::Mat& matimageresult = *imageresult;
	cv::Mat& matImageMaskResult = *imagemaskresult;
	cv::Mat& matImageValidCount = *imagevalidcount;

	//
	if (imagesaveragetool->Run_16range()) {
		matimageresult = imagesaveragetool->ImageAverage;
		matImageMaskResult = imagesaveragetool->ImageMaskOut;
		matImageValidCount = imagesaveragetool->ImageValidCount;
		return true;
	}
	else {
		return false;
	}
}


extern "C" DLL_API  int Run_ImagesAverageTool_StandartDeviation_16range(ImagesAverageTool* imagesaveragetool, cv::Mat* imageresultaverage, cv::Mat* imageresultStandartDeviation, cv::Mat* imagemaskresult, cv::Mat* imagevalidcount) {
	//
	cv::Mat& matimageresultaverage = *imageresultaverage;
	cv::Mat& matimageresultStandartDeviation = *imageresultStandartDeviation;
	cv::Mat& matImageMaskResult = *imagemaskresult;
	cv::Mat& matImageValidCount = *imagevalidcount;
	//
	if (imagesaveragetool->Run_StandartDeviation_16range()) {
		matimageresultaverage = imagesaveragetool->ImageAverage;
		matimageresultStandartDeviation = imagesaveragetool->ImageStandartDeviation;
		matImageMaskResult = imagesaveragetool->ImageMaskOut;
		matImageValidCount = imagesaveragetool->ImageValidCount;
		return true;
	}
	else {
		return false;
	}
}
