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



struct ParamNamesID_datamatrix_h {
	//【通用参数】
	////最大读码个数
	//int nummax_ID;
	//// 超时(ms)退出
	//int timeout = -1;
	// 基础属性
	int polarity_ID = 2;  // 0：dark_on_light | 1：light_on_dark | 2：any
	int mirrored_ID = 2;            // 0：no | 1：yes | 2：any 
	// 模块属性
	int module_size_min_ID = 6;    // 推荐≥3-4像素
	int module_size_max_ID = 20;
	// 质量检测
	double quality_isoiec15415_aperture_size_ID = 0.8;  // [0.0-1.0]
	int quality_isoiec15415_reflectance_reference_ID = 255;
	// 系统行为
	int strict_model_ID = 0;      //0： yes | 1：no
	//【datamatrix定制参数】
	 // 基础设置
	int default_parameters_ID = 0; // 0：standard|1：enhanced|2：maximum_recognition
	// 符号尺寸与形状
	int symbol_cols_min_ID = 10;  // 列范围[10,12,...,144]
	int symbol_cols_max_ID = 144;
	int symbol_rows_min_ID = 8;   // 行范围[8,10,...,144]
	int symbol_rows_max_ID = 144;
	int symbol_shape_ID = 2;  // rectangle|square|any：
	int symbol_size_min_ID = -1;  // 设置方形符号尺寸
	int symbol_size_max_ID = -1;
	// 解码参数
	double slant_max_ID = 0.1745;                  // 最大倾斜弧度(0~0.5235)
	int finder_pattern_tolerance_ID = 0; // 0：low|1：high|2：any
	int alternating_pattern_tolerance_ID = 0; // 0：low|1：medium|2：high
	int module_grid_ID = 0;          // 0：fixed|1：variable|2：any
	// 质量检测
	int quality_isoiec15415_decode_algorithm_ID = 0; // 0：robust|1：reference
	int decoding_scheme_ID = 0;    // 0：default|1：raw
	int candidate_selection_ID = 0; // 0：default|1：extensive
	//【是否输出质量信息】
	int qualityinfo_ID;            //0:不输出 1：ISO/IE 15415标准 2：SEMIT10标准 3：AIMDPM标准
};




struct ParamNamesID {
	double m_iMaxTime_ID;
	int m_iNumMax_ID;
	//
	int m_iMaxSize_ID;
	//
	ParamNamesID_datamatrix_h paramsdatamatrix_h;
};





class IDTool_QrCode:public InsVision2DBase {
public:
	bool Run();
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
	int IfOpenHalcon = 0;
public:
	bool Run();
	bool Run_ins();
	bool Run_hev();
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
    ////////////////////////////////////////////////////////////////////////////////////////////// /为halcon读datamatrtrix码额外引入的参数
	//int nummax_id;
	//int timeout_id = -1;
	std::string polarity_id = "dark_on_light";  // dark_on_light | light_on_dark | any
	std::string mirrored_id = "any";            // no | yes | any 
	int module_size_min_id = 6;    // 推荐≥3-4像素
	int module_size_max_id = 20;
	double quality_isoiec15415_aperture_size_id = 0.8;  // [0.0-1.0]
	int quality_isoiec15415_reflectance_reference_id = 255;
	std::string strict_model_id = "yes";      // yes | no
	std::string default_parameters_id = "standard_recognition"; // standard|enhanced|maximum_recognition
	std::string trained_id = "";  // 训练状态控制
	int symbol_cols_min_id = 10;  // 列范围[10,12,...,144]
	int symbol_cols_max_id = 144;
	int symbol_rows_min_id = 8;   // 行范围[8,10,...,144]
	int symbol_rows_max_id = 144;
	std::string symbol_shape_id = "any";  // rectangle|square|any
	int symbol_size_min_id = -1;  // 设置方形符号尺寸
	int symbol_size_max_id = -1;
	double slant_max_id = 0.1745;                  // 最大倾斜弧度(0~0.5235)
	std::string finder_pattern_tolerance_id = "low"; // low|high|any
	std::string alternating_pattern_tolerance_id = "low"; // low|medium|high
	std::string module_grid_id = "fixed";          // fixed|variable|any
	std::string quality_isoiec15415_decode_algorithm_id = "robust"; // robust|reference
	std::string decoding_scheme_id = "default";    // default|raw
	std::string candidate_selection_id = "default"; // default|extensive
	//
	int qualityinfo_id = 0;
public:
/// ////////////////////////////////////////////////////////////////////////////////////////////为halcon读datamatrix码额外引入的输出
	vector<int> Mirroreds;
	vector<int> Polaritys;
	/*
0：overall quality：所有单项评分中的最小值（即总评分）
1：contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
2：modulation（调制）：模块的黑白强度振幅，调制越明显，越容易识别黑白模块，评分越高。调制评分还与纠错等级有关
3：fixed pattern damage（定位图形损坏）：用于定位和解码的图形区域的破损情况评估
4：decode（解码评分）：如果依据标准参考解码器能成功解码，得分为 4，否则为 0。注意 HALCON 的实际解码器比参考算法更强，可能能解出但评分为 0
5：axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
6：grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
7：unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
8：reflectance margin（反射裕度）：类似调制，但专注于模块是否被正确分类
9：print growth（打印扩张）：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
10：contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
11：aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	vector <vector<float>> quality_isoiec15415;            //（12个浮点值，0-4级）
	/*
0：overall quality：【na】
1：contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
2：modulation（调制）：【na】
3：fixed pattern damage（定位图形损坏）：【na】
4：decode（解码评分）：【na】
5：axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
6：grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
7：unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
8：reflectance margin（反射裕度）：【na】
9：print growth（打印扩张）：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
10：contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
11：aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	vector <vector<float>> quality_isoiec15415_values;    //（12个浮点值，归一化到0.0-1.0或实际测量值）
	//
	/*
0-7:四个角点的坐标：
8-9:Rows 与 Columns 表示该符号的 行数和列数。
10:Symbol Contrast（符号对比度）：表示深色与浅色模块之间的灰度对比度，以百分比表示，相对于整个灰度范围（对于 BYTE 图像是 0–255）。
11:Symbol Contrast SNR：对应的 信噪比（SNR）。若该值为无限大，将返回 'N/A'。
12-13:Horizontal Mark Growth 和 Vertical Mark Growth：分别表示水平与垂直方向上，黑白交替图案中的深色模块相对于一个周期（深色模块 + 空白模块）长度的百分比。
	  最优值为 50%,若交替图案部分被遮挡，将返回 'N/A'。
14-15:Data Matrix Cell Width 和 Data Matrix Cell Height：表示模块的 平均宽度和高度，由四个角点与行列数共同计算得出。
16-17:Horizontal Mark Misplacement 与 Vertical Mark Misplacement：表示交替图案中深色模块中心的偏移量，分别在水平方向和垂直方向上进行评估。偏移量相对于单元格宽度或高度，以百分比表示。若部分交替图案被遮挡，将返回 'N/A'。
18:Cell Defects：表示识别错误的模块（symbol pixels）占所有模块的百分比。
19:Finder Pattern Defects：表示定位图案（finder pattern）中被错误分类的像素占比。
20:Unused Error Correction：对于每个 Reed-Solomon 纠错块，表示其尚未使用的纠错能力，以百分比或相应单位表示。
	*/
	vector <vector<float>> quality_semi_t10_values;      //（21个浮点值，具体长度取决于RS纠错块数）
	//
	/*
 0:overall quality：所有单项评分中的最小值（即总评分）
 1:cell contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
 2:cell modulation（调制）：模块的黑白强度振幅，调制越明显，越容易识别黑白模块，评分越高。调制评分还与纠错等级有关
 3:fixed pattern damage（定位图形损坏）：用于定位和解码的图形区域的破损情况评估
 4:decode（解码评分）：如果依据标准参考解码器能成功解码，得分为 4，否则为 0。注意 HALCON 的实际解码器比参考算法更强，可能能解出但评分为 0
 5:axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
 6:grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
 7:unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
 8:mean light(比iso多出来的)：图像中亮模块中心的平均灰度值估计，范围为 0.0 到 1.0，对应 0% 到 100%（255 灰度）。
 9:reflectance margin（反射裕度）：类似调制，但专注于模块是否被正确分类
 10:print growth：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
 11:contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
 12:aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	vector <vector<float>> quality_aimdpm_1_2006;           //（13个浮点值，0-4级）
	/*
 0:overall quality：【na】
 1:cell contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
 2:cell modulation（调制）：【na】
 3:fixed pattern damage（定位图形损坏）：【na】
 4:decode（解码评分）：【na】
 5:axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
 6:grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
 7:unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
 8:mean light(比iso多出来的)：图像中亮模块中心的平均灰度值估计，范围为 0.0 到 1.0，对应 0% 到 100%（255 灰度）。
 9:reflectance margin（反射裕度）：【na】
 10:print growth：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
 11:contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
 12:aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	vector <vector<float>> quality_aimdpm_1_2006_values;    //（13个浮点值）
public:
	double  start, time0, time1, time2, time3, time4, time5, time6;
};





//////给ID工具的读码结果
struct IDResult
{
	//Ins和halcon通用读码结果
	ccInsRotatedRect Locate;
	wchar_t* Text;
	double PPM;
	int id;
	//【halcon额外的结果】
	int Mirrored;
	int Polarity;
	//
	/*
0：overall quality：所有单项评分中的最小值（即总评分）
1：contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
2：modulation（调制）：模块的黑白强度振幅，调制越明显，越容易识别黑白模块，评分越高。调制评分还与纠错等级有关
3：fixed pattern damage（定位图形损坏）：用于定位和解码的图形区域的破损情况评估
4：decode（解码评分）：如果依据标准参考解码器能成功解码，得分为 4，否则为 0。注意 HALCON 的实际解码器比参考算法更强，可能能解出但评分为 0
5：axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
6：grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
7：unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
8：reflectance margin（反射裕度）：类似调制，但专注于模块是否被正确分类
9：print growth（打印扩张）：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
10：contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
11：aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	float* quality_isoiec15415;            //（12个浮点值）
	int  quality_isoiec15415_num;
	/*
0：overall quality：【na】
1：contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
2：modulation（调制）：【na】
3：fixed pattern damage（定位图形损坏）：【na】
4：decode（解码评分）：【na】
5：axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
6：grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
7：unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
8：reflectance margin（反射裕度）：【na】
9：print growth（打印扩张）：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
10：contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
11：aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	float* quality_isoiec15415_values;    //（12个浮点值，归一化到0.0-1.0或实际测量值）
	int  quality_isoiec15415_values_num;
	/*
0-7:四个角点的坐标：
8-9:Rows 与 Columns 表示该符号的 行数和列数。
10:Symbol Contrast（符号对比度）：表示深色与浅色模块之间的灰度对比度，以百分比表示，相对于整个灰度范围（对于 BYTE 图像是 0–255）。
11:Symbol Contrast SNR：对应的 信噪比（SNR）。若该值为无限大，将返回 'N/A'。
12-13:Horizontal Mark Growth 和 Vertical Mark Growth：分别表示水平与垂直方向上，黑白交替图案中的深色模块相对于一个周期（深色模块 + 空白模块）长度的百分比。
	  最优值为 50%,若交替图案部分被遮挡，将返回 'N/A'。
14-15:Data Matrix Cell Width 和 Data Matrix Cell Height：表示模块的 平均宽度和高度，由四个角点与行列数共同计算得出。
16-17:Horizontal Mark Misplacement 与 Vertical Mark Misplacement：表示交替图案中深色模块中心的偏移量，分别在水平方向和垂直方向上进行评估。偏移量相对于单元格宽度或高度，以百分比表示。若部分交替图案被遮挡，将返回 'N/A'。
18:Cell Defects：表示识别错误的模块（symbol pixels）占所有模块的百分比。
19:Finder Pattern Defects：表示定位图案（finder pattern）中被错误分类的像素占比。
20:Unused Error Correction：对于每个 Reed-Solomon 纠错块，表示其尚未使用的纠错能力，以百分比或相应单位表示。
	*/
	float* quality_semi_t10_values;      //（21+个浮点值，具体长度取决于RS纠错块数）
	int  quality_semi_t10_values_num;
	//
	/*
 0:overall quality：所有单项评分中的最小值（即总评分）
 1:cell contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
 2:cell modulation（调制）：模块的黑白强度振幅，调制越明显，越容易识别黑白模块，评分越高。调制评分还与纠错等级有关
 3:fixed pattern damage（定位图形损坏）：用于定位和解码的图形区域的破损情况评估
 4:decode（解码评分）：如果依据标准参考解码器能成功解码，得分为 4，否则为 0。注意 HALCON 的实际解码器比参考算法更强，可能能解出但评分为 0
 5:axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
 6:grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
 7:unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
 8:mean light(比iso多出来的)：图像中亮模块中心的平均灰度值估计，范围为 0.0 到 1.0，对应 0% 到 100%（255 灰度）。
 9:reflectance margin（反射裕度）：类似调制，但专注于模块是否被正确分类
 10:print growth：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
 11:contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
 12:aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	float* quality_aimdpm_1_2006;           //（13个浮点值）
	int  quality_aimdpm_1_2006_num;

	/*
 0:overall quality：【na】
 1:cell contrast（对比度）：符号中像素强度的最小值与最大值之差，对比度高评分就好。
 2:cell modulation（调制）：【na】
 3:fixed pattern damage（定位图形损坏）：【na】
 4:decode（解码评分）：【na】
 5:axial non-uniformity（轴向非均匀性）：模块的宽高比是否接近 1
 6:grid non-uniformity（网格非均匀性）：是否存在透视畸变或其他非仿射变形
 7:unused error correction（未使用的纠错能力）：表示纠错能力的剩余量，间接反映解码可靠性
 8:mean light(比iso多出来的)：图像中亮模块中心的平均灰度值估计，范围为 0.0 到 1.0，对应 0% 到 100%（255 灰度）。
 9:reflectance margin（反射裕度）：【na】
 10:print growth：模块是否扩大或缩小，此项不计入总评分，但可用作附加信息
 11:contrast uniformity（对比度均匀性）：模块中的最小调制值（不是评分，是实数）
 12:aperture（光圈大小）：用于合成参考灰度图像的光圈大小，单位是模块大小
	*/
	float* quality_aimdpm_1_2006_values;    //（13个浮点值）
	int  quality_aimdpm_1_2006_values_num;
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
