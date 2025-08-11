#pragma once
#include<opencv2/opencv.hpp>
#include "opencv2/core/hal/hal.hpp"
#include "opencv2/core.hpp"
#include<iostream>
#include<math.h>
#include <time.h>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"

using namespace std;


#define auto_AscII 1397560936  

struct ParamNamesSearchMax_Train {
	double AngleStart_Train;
	double AngleExtent_Train;
	double AngleStep_Train;
	double ScaleRMin_Train;
	double ScaleRMax_Train;
	double ScaleRStep_Train;
	double ScaleCMin_Train;
	double ScaleCMax_Train;
	double ScaleCStep_Train;
	int NumLevels_Train;

	int IfAutoNumLevels_Train;
	int IfAutoAngleStep_Train;
	int IfAutoScaleStep_Train;
};

struct ParamNamesSearchMax_Run{
	double AngleStart_Run;
	double AngleExtent_Run;
	double ScaleRMin_Run;
	double ScaleRMax_Run;
	double ScaleCMin_Run;
	double ScaleCMax_Run;
	//
	double MinScore_Run;
	double MaxOverlap_Run;
	int NumMatches_Run;

};


struct MatchResult {
	cv::Point2f Center;
	double Angle;
	double Score;
	double ScaleX;
	double ScaleY;
	//
	MatchResult()
	{
		Center = cv::Point2f(-1, -1);
		Angle = Score = 0;
		ScaleX = ScaleY = 1;
	}
	MatchResult(cv::Point2f CenterIn, double AngleIn, double ScoreIn)
	{
		Center = CenterIn;
		Angle = AngleIn;
		Score = ScoreIn;
		ScaleX = ScaleY = 1;
	}

	MatchResult(cv::Point2f CenterIn, double AngleIn, double ScoreIn, double ScaleIn)
	{
		Center = CenterIn;
		Angle = AngleIn;
		Score = ScoreIn;
		ScaleX = ScaleIn;
		ScaleY = ScaleIn;
	}


	MatchResult(cv::Point2f CenterIn, double AngleIn, double ScoreIn, double ScaleXIn, double ScaleYIn)
	{
		Center = CenterIn;
		Angle = AngleIn;
		Score = ScoreIn;
		ScaleX = ScaleXIn;
		ScaleY = ScaleYIn;
	}
};



class SearchMax:public InsVision2DBase {
public:
	SearchMax();
	//
	bool SetParameter_Run(ParamNamesSearchMax_Run ParamName);
	bool SetParameter_Train(ParamNamesSearchMax_Train ParamName, float& AngleStep_Train_, float&ScaleStep_Train_, int& NumLevels_Train_);
	//
	void CreateNccModel();
	void FindNccModel();
	//
	void ClearNccModel();
	//
	bool CountNumLevelsAuto();  //自动计算金字塔层数
	bool CountAngelStepAuto();  //自动计算旋转角度步长
	bool CountScaleStepAuto();   //自动计算缩放步长

	//存储模板和读取模板模块
	bool WriteModel(string path);
	bool ReadModel(string path);

public:
	//【建模图像】
	cv::Mat ImageTemplate;
	cv::Mat ImageMask;
	//【匹配图像】
	cv::Mat ImageInput;
	cv::Mat ImageMaskRun;
public:
	void  CreateMask_Train(double x, double y, double radiusL, double radiusS, double angle, int flag);
	void  CreateMask_Train(vector<cv::Point> polygon, int flag);
	void  CreateMask_Run(double x, double y, double radiusL, double radiusS, double angle, int flag);
	void  CreateMask_Run(vector<cv::Point> polygon, int flag);
private:
	cv::Mat Crop_Mask_Mat(cv::Mat &ImageInput, cv::Mat& ImageMask);
	cv::Mat ImageRotate(cv::Mat image, double angle);
	void PyrDown(cv::Mat ImageInput, cv::Mat& ImageDown, int NumLevels);
	vector<cv::Point2f> GetRotatePoints(cv::Mat ImageInput, cv::Rect inRect, double angle);
	//
	vector <MatchResult> FindNccModelsDown_mask_1(cv::Mat& ImageInput, cv::Mat& ImageMask);
	//
	cv::Point getNextMaxLoc(cv::Mat& result, cv::Point maxLoc, int minValue, int templatW, int templatH, double MaxOverlap);
public:
	//输出结果
	vector<MatchResult> ResultsOut;
public:
	//【创建模板】
	//输入
	int	NumLevels_Train;
	double AngleStart_Train = -0.1;
	double AngleExtent_Train = 0.2;
	double AngleStep_Train = 0.1;
	double ScaleRMin_Train = 0.9;
	double ScaleRMax_Train = 1.2;
	double ScaleRStep_Train = 0.1;
	double ScaleCMin_Train = 0.9;
	double ScaleCMax_Train = 1.2;
	double ScaleCStep_Train = 0.1;

	//【运行参数】
	double AngleStart_Run;
	double AngleExtent_Run;
	double ScaleRMin_Run;
	double ScaleRMax_Run;
	double ScaleCMin_Run;
	double ScaleCMax_Run;
	double MinScore_Run;
	int NumMatches_Run;
	double MaxOverlap_Run;


public:
	//中间变量
	vector<cv::Mat> Models;
	vector<cv::Mat> Masks;
	vector<vector<double>> Informations;  //offsetwidth/offsetheight/angle/scalex/scaley/offsetwidthorig/offsetheightorig
private:
	vector<cv::Mat> Models_Orig;
	vector<cv::Mat> Masks_Orig;
	cv::TemplateMatchModes matchMode = cv::TM_CCOEFF_NORMED;
private:
	//模版在做金字塔下采样时真实的采样比例
	double ScaleingPyrDownX_Template = 1.0 / pow(2, NumLevels_Train);
	double ScaleingPyrDownY_Template = 1.0 / pow(2, NumLevels_Train);
public:
	double getProcessingTime();
	void matchTemplate_parallel(cv::Mat& Input, double Angle, double ScaleX, double ScaleY, vector<vector<double>>& matchresult);
	void matchTemplate_parallel_Down(cv::Mat& Input, vector<cv::Mat>& matchresult);
	void matchTemplate_withoutparallel(cv::Mat& Input, double Angle, double ScaleX, double ScaleY, map<int, vector<double>>& matchresult);
	void matchTemplate_withoutparallel_Down(cv::Mat& Input, map<int, cv::Mat>& matchresult);
private:
	double ProcessingTime;
	mutex t_mutex;
private:
	double start, time1, time2, time3, time4;
private:
	int isrunning = 0;
	int istraining = 0;
private:
	void integral_ins(const cv::Mat& img, cv::Mat& sum, cv::Mat& sqsum);
	void meanStdDev_ins(const cv::Mat& img, cv::Scalar& mean, cv::Scalar& stddev);
	bool matchTemplate_ins(cv::Mat& img, cv::Mat& templ, cv::Mat& result);
};




typedef struct _MyMatchResult {
	double CenterX;
	double CenterY;
	double Angle;
	double Score;
	double ScaleX;
	double ScaleY;
}MyMatchResult;

