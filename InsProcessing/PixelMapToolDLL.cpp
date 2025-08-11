#include"pch.h"
#include"PixelMapTool.h"
#include"LicenseChecker.h"





/////////////PixelMap
//【1】控制类
extern "C" DLL_API RUNTYPE CreatePixelMapInstance(PixelMapTool *& pixelmaptool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	pixelmaptool = new PixelMapTool();
	//
	return res;
}

extern "C" DLL_API void DestroyPixelMapInstance(PixelMapTool *pixelmaptool) {
	if (pixelmaptool != nullptr) {
		delete pixelmaptool;
	}
	pixelmaptool = nullptr;
}

extern "C" DLL_API void SetImagePixelMapInputImage(PixelMapTool *pixelmaptool, ccInsImage InputImage) {
	pixelmaptool->ImageInput = transMyImagetoMat(InputImage);
	//
	pixelmaptool->ImageInputHeight = InputImage.height;
	pixelmaptool->ImageInputWidth = InputImage.width;
}



extern "C" DLL_API bool SetImagePixelMapRangeImage(PixelMapTool *pixelmaptool, ccInsImage RangeImage) {
	if (pixelmaptool->ImageInput.type()!= CV_16UC1 || RangeImage.height!= pixelmaptool->ImageInputHeight || RangeImage.width != pixelmaptool->ImageInputWidth) {
		return false;
	}
	else {
		pixelmaptool->ImageRange_16 = transMyImagetoMat(RangeImage);
		return true;
	}
}





extern "C" DLL_API bool SetParametersPixelMap(PixelMapTool *pixelmaptool, ParamNamesPixelMap params) {
	return pixelmaptool->SetParameters(params);
}



extern "C" DLL_API void GetImagePixelMapImage(PixelMapTool *pixelmaptool, cv::Mat* outMat) {
	auto& mat = *outMat;
	pixelmaptool->ImageResult.copyTo(mat);

}


//获取查找表
//extern "C" DLL_API void GetMap(PixelMapTool *pixelmaptool, int*& Map_x, int*& Map_y, int& MapLength) {
//	MapLength = pixelmaptool->Map.size();
//	Map_x = new int[MapLength];
//	Map_y = new int[MapLength];
//	for (int i = 0; i < MapLength; i++) {
//		Map_x[i] = i;
//		Map_y[i] = pixelmaptool->Map[i];
//	}
//	return;
//}





//【2】基准点计算类

//线性
extern "C" DLL_API  void ResetLinear(PixelMapTool *pixelmaptool, int numPts, int*& pointsbase_x, int*& pointsbase_y, int& numpolygon)
{
	vector<cv::Point> MapBasePoints;
	pixelmaptool->CountLinearBasePoints(numPts,MapBasePoints);
	//
	numpolygon = MapBasePoints.size();
	pointsbase_x = new int[numpolygon];
	pointsbase_y = new int[numpolygon];
	for (int i = 0; i < numpolygon; i++) {
		pointsbase_x[i] = MapBasePoints[i].x;
		pointsbase_y[i] = MapBasePoints[i].y;
	}

	return;

}

//量化
extern "C" DLL_API  void ResetQuantized(PixelMapTool *pixelmaptool, int numPts, int*& pointsbase_x, int*& pointsbase_y, int& numpolygon)
{
	vector<cv::Point> MapBasePoints;
	pixelmaptool->CountQuantizedBasePoints(numPts, MapBasePoints);
	//
	numpolygon = MapBasePoints.size();
	pointsbase_x = new int[numpolygon];
	pointsbase_y = new int[numpolygon];
	for (int i = 0; i < numpolygon; i++) {
		pointsbase_x[i] = MapBasePoints[i].x;
		pointsbase_y[i] = MapBasePoints[i].y;
	}

	return;
}


//计算
extern "C" DLL_API  void CountMapBasePoints(PixelMapTool *pixelmaptool, int*& pointsbase_x, int*& pointsbase_y, int& numpolygon) {
	vector<cv::Point> MapBasePoints;
	pixelmaptool->CountMapBasePoints( MapBasePoints);
	//
	numpolygon = MapBasePoints.size();
	pointsbase_x = new int[numpolygon];
	pointsbase_y = new int[numpolygon];
	for (int i = 0; i < numpolygon; i++) {
		pointsbase_x[i] = MapBasePoints[i].x;
		pointsbase_y[i] = MapBasePoints[i].y;
	}

	return;
}






//【3】灰度统计获取
extern "C" DLL_API bool GetHistogram(PixelMapTool *pixelmaptool,
	int*& histogramoutput, int& histogramoutputlength) {
	vector<int> histogram;
	bool flag = pixelmaptool->GetHistogram(histogram);
	//
	if (flag == true) {
		histogramoutputlength = histogram.size();
		histogramoutput = new int[histogramoutputlength];
		for (int i = 0; i < histogram.size(); i++) {
			histogramoutput[i] = histogram[i];
		}
		return true;
	}
	else {
		return false;
	}
	return true;
}




extern "C" DLL_API bool GetLogHistogram(PixelMapTool *pixelmaptool,
	int*& loghistogramoutput, int& loghistogramoutputlength) {
	vector<int> histogram;
	bool flag = pixelmaptool->GetLogHistogram(histogram);
	//
	if (flag == true) {
		loghistogramoutputlength = histogram.size();
		loghistogramoutput = new int[loghistogramoutputlength];
		for (int i = 0; i < histogram.size(); i++) {
			loghistogramoutput[i] = histogram[i];
		}
		return true;
	}
	else {
		return false;
	}
	return true;
}





//【4】执行pixelmap
extern "C" DLL_API bool  RunPixelMap(PixelMapTool *pixelmaptool, int* pointsinputx, int* pointsinputy, int numpointsinput) {
	vector<cv::Point> PointsInput;
	for (int i = 0; i < numpointsinput; i++) {
		PointsInput.push_back(cv::Point(pointsinputx[i], pointsinputy[i]));
	}
	//
	bool flag = pixelmaptool->RunPixelMap(PointsInput);
	return flag;
}





