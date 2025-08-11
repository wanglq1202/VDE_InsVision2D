#include "pch.h"
#include "SearchMax.h"
#include"LicenseChecker.h"


#ifdef INSSEARCHMAX_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif




extern "C" DLL_API RUNTYPE CreateSearchMaxInstance(SearchMax *& searchmax) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	searchmax = new SearchMax();

	return res;
}


extern "C" DLL_API  void DestroySearchMaxInstance(SearchMax *searchmax) {
	if (searchmax != NULL)
		delete searchmax;
}


extern "C" DLL_API  void DestroyResultInstance(MyMatchResult *results) {
	if (results != NULL)
		delete results;
}





//
extern "C" DLL_API  bool SetTemplateImage(SearchMax *searchmax, unsigned char * data, int width, int height, int stride,int channels) {
	if (channels == 1) {
		searchmax->ImageTemplate = cv::Mat(height, width, CV_8UC1);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *ptr1 = searchmax->ImageTemplate.ptr(i);
			memcpy(ptr1, data + i * stride, width);
		}
		return true;
	}
	else if (channels == 3) {
		searchmax->ImageTemplate = cv::Mat(height, width, CV_8UC3);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *p = searchmax->ImageTemplate.ptr<uchar>(i);
			for (int j = 0; j < width; ++j) {
				p[3 * j] = data[i * stride + j * 3];
				p[3 * j + 1] = data[i * stride + j * 3 + 1];
				p[3 * j + 2] = data[i * stride + j * 3 + 2];
			}
		}
		return true;
	}
	return false;
}



extern "C" DLL_API  bool SetInputImage(SearchMax *searchmax, unsigned char * data, int width, int height, int stride,int channels) {
	if (channels == 1) {
		searchmax->ImageInput = cv::Mat(height, width, CV_8UC1);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *ptr1 = searchmax->ImageInput.ptr(i);
			memcpy(ptr1, data + i * stride, width);
		}
		return true;
	}
	else if (channels == 3) {
		searchmax->ImageInput = cv::Mat(height, width, CV_8UC3);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *p = searchmax->ImageInput.ptr<uchar>(i);
			for (int j = 0; j < width; ++j) {
				p[3 * j] = data[i * stride + j * 3];
				p[3 * j + 1] = data[i * stride + j * 3 + 1];
				p[3 * j + 2] = data[i * stride + j * 3 + 2];
			}
		}
		return true;
	}
	return false;
}



extern "C" DLL_API  bool SetMaskImage(SearchMax *searchmax, unsigned char * data, int width, int height, int stride,int channels) {
	if (channels == 1) {
		searchmax->ImageMask = cv::Mat(height, width, CV_8UC1);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *ptr1 = searchmax->ImageMask.ptr(i);
			memcpy(ptr1, data + i * stride, width);
		}
		return true;
	}
	else if (channels == 3) {
		searchmax->ImageMask = cv::Mat(height, width, CV_8UC3);
		for (int i = 0; i < height; ++i)
		{
			unsigned char *p = searchmax->ImageMask.ptr<uchar>(i);
			for (int j = 0; j < width; ++j) {
				p[3 * j] = data[i * stride + j * 3];
				p[3 * j + 1] = data[i * stride + j * 3 + 1];
				p[3 * j + 2] = data[i * stride + j * 3 + 2];
			}
		}
		return true;
	}
	return false;
}


//
extern "C" DLL_API  bool SetParameterSearchMax_Train(SearchMax *searchmax, ParamNamesSearchMax_Train ParamName, float& AngleStep_Train_, float&ScaleStep_Train_, int& NumLevels_Train_) {
	bool  flag = searchmax->SetParameter_Train(ParamName,  AngleStep_Train_,ScaleStep_Train_,NumLevels_Train_);
	//searchmax->Models.clear();
	//searchmax->Masks.clear();
	//searchmax->Informations.clear();
	//searchmax->CreateNccModel();
	return flag;
}



extern "C" DLL_API  bool SetParameterSearchMax_Run(SearchMax *searchmax, ParamNamesSearchMax_Run ParamName) {
	bool  flag = searchmax->SetParameter_Run(ParamName);
	return flag;
}





//
extern "C" DLL_API  void CreateNccModel(SearchMax *searchmax) {
	searchmax->CreateNccModel();
}


extern "C" DLL_API  int FindNccModel(SearchMax *searchmax, MyMatchResult*&results) {
	searchmax->FindNccModel();
	results = new MyMatchResult[searchmax->ResultsOut.size()];
	//
	for (int i = 0; i < searchmax->ResultsOut.size();i++) {
		results[i].CenterX = searchmax->ResultsOut[i].Center.x;
		results[i].CenterY = searchmax->ResultsOut[i].Center.y;
		results[i].Angle = searchmax->ResultsOut[i].Angle;
		results[i].Score = searchmax->ResultsOut[i].Score;
		results[i].ScaleX = searchmax->ResultsOut[i].ScaleX;
		results[i].ScaleY = searchmax->ResultsOut[i].ScaleY;
	}
	return searchmax->ResultsOut.size();
}


//
extern "C" DLL_API  void ClearNccModel(SearchMax *searchmax) {
	searchmax->ClearNccModel();
}
//
extern "C" DLL_API  bool CountNumLevelsAuto(SearchMax *searchmax,int& NumLevelsAuto) {
	if (searchmax->CountNumLevelsAuto()) {
		NumLevelsAuto = searchmax->NumLevels_Train;
		return true;
	}
	else {
		NumLevelsAuto = -1;
		return false;
	}
}


extern "C" DLL_API  bool CountAngelStepAuto(SearchMax *searchmax,float& AngleStepAuto) {
	if (searchmax->CountAngelStepAuto()) {
		AngleStepAuto = searchmax->AngleStep_Train;
		return true;
	}
	else {
		AngleStepAuto = -1;
		return false;
	}

}


extern "C" DLL_API  bool CountScaleStepAuto(SearchMax *searchmax, float& ScaleStepAuto) {
	if (searchmax->CountScaleStepAuto()) {
		ScaleStepAuto = min(searchmax->ScaleRStep_Train, searchmax->ScaleCStep_Train);
		return true;
	}
	else {
		ScaleStepAuto = -1;
		return false;
	}

}

//存储模板和读取模板模块
extern "C" DLL_API  bool WriteModel(SearchMax *searchmax, string path) {
	return searchmax->WriteModel(path);
}


extern "C" DLL_API  bool ReadModel(SearchMax *searchmax, string path) {
	return searchmax->ReadModel(path);
}



extern "C" DLL_API  double getProcessingTime(SearchMax *searchmax) {
	return searchmax->getProcessingTime();
}





DLL_API void  CreateMask_Train_ellipse(SearchMax *searchmax, double x, double y, double radiusL, double radiusS, double angle, int flag) {
	searchmax->CreateMask_Train( x,  y,  radiusL,  radiusS,  angle,  flag);


}
DLL_API void  CreateMask_Train_polygon(SearchMax *searchmax, double* polygonx, double* polygony, int numpolygon, int flag) {
	vector<cv::Point> points;
	for (int i = 0; i < numpolygon;i++) {
		points.push_back(cv::Point(polygonx[i], polygony[i]));
	}
	//
	searchmax->CreateMask_Train(points,flag);

}



DLL_API void  CreateMask_Run_ellipse(SearchMax *searchmax, double x, double y, double radiusL, double radiusS, double angle, int flag) {
	searchmax->CreateMask_Run(x, y, radiusL, radiusS, angle, flag);
}



DLL_API void  CreateMask_Run_polygon(SearchMax *searchmax, double* polygonx, double* polygony, int numpolygon, int flag) {
	vector<cv::Point> points;
	for (int i = 0; i < numpolygon; i++) {
		points.push_back(cv::Point(polygonx[i], polygony[i]));
	}
	//
	searchmax->CreateMask_Run(points, flag);
}