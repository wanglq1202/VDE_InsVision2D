#pragma once
//opencv
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/wechat_qrcode.hpp>
#include <iostream>
#include "dmtx.h"
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"

using namespace std;







struct ParamNamesID {
	double m_iMaxTime_ID;
	int m_iNumMax_ID;
	//
	int m_iMaxSize_ID;
};





class IDTool_QrCode:public InsVision2DBase {
public:
	bool Run();
	//bool Run_QrWechat_Rotated(const Mat&IDImage, std::vector<std::string>& text, int NumMax);
	bool Run_forcheckboard();
public:
	IDTool_QrCode();
	IDTool_QrCode(const std::string path);
	IDTool_QrCode(const std::string path, int NumMax);
public:
	cv::Mat genQRCode(std::string text, int scale, int&size);
	void paintQRCode(cv::Mat& qrImage, std::string text, int scale, cv::Point2d center, double angle);
	void paintQRCode_translate(cv::Mat& qrImage, std::string text, int scale, cv::Point lefttopoffset);
	bool genCalibrationTarget(int CalibtargetWidth, int CalibtargetHeight, float pitchsize, int maxsquaresize,
		int qr_interval_col, int qr_interval_row, int qr_squaresize, int flag_startsquare, int& squaresize, float& dpi, cv::Mat& calibimage);
public:
	bool SetParameters(ParamNamesID param);
public:
	cv::Mat ImageInput;
	std::vector<std::string> Text;
	vector<vector<cv::Point2f>> LocatePointss;
	vector<cv::RotatedRect> Locates;
	//vector<cv::Mat> Matrixes;
	vector<double> PPMs;
	vector<int> IfFlips;
public:
	int m_iNumMax;
	int m_isizeMax;
private:
	cv::wechat_qrcode::WeChatQRCode detector;
private:
	double start, time0, time1, time2, time3, time4, time5, time6;
};







class IDTool_DataMatrix :public InsVision2DBase {
public:
	bool Run();
	//bool Run_DataMatrixlibdmtx_Rotated(cv::Mat& ImageInput, std::vector<std::string>& Text, double MaxTime, int NumMax);
public:
	IDTool_DataMatrix(double time, int numMax);
	IDTool_DataMatrix();
public:
	bool SetParameters(ParamNamesID param);
public:
	cv::Mat ImageInput;
	std::vector<std::string> Text;
	vector<cv::RotatedRect> Locates;
	vector<double> PPMs;
public:
	double m_iMaxTime = 10;
	int m_iNumMax = 10;
public:
	double  start, time0, time1, time2, time3, time4, time5, time6;
};





//////给ID工具的读码结果

struct IDResult
{
	ccInsRotatedRect Locate;
	wchar_t* Text;
	double PPM;
	int id;
};


struct IDResults
{
	IDResult* IDResult;
	int numResults;
};





//////给Checkboard工具的读码结果

struct IDResultCheckboard
{
	ccInsRotatedRect Locate;
	wchar_t* Text;
	double PPM;
	int id;
	//checkboard工具用到的变换矩阵
	double point_tl_x;
	double point_tl_y;
	double point_tr_x;
	double point_tr_y;
	double point_br_x;
	double point_br_y;
	double point_bl_x;
	double point_bl_y;
	int IfFlip;
};


struct IDResultCheckboards
{
	IDResultCheckboard* IDResult;
	int numResults;
};
