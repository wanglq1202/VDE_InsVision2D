#include"pch.h"
#include"InsCATLMeasuregaps.h"



#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



///////////////////////////////////////////////////////////////////////////////【1】
extern "C" DLL_API  void CreateCATLMeasuregapsInstance(InsMeasureGaps *& tool) {
	tool = new InsMeasureGaps();
}


extern "C" DLL_API  void DestroyCATLMeasuregapsInstance(InsMeasureGaps *tool) {
	if (tool != NULL)
		delete tool;
}








extern "C" DLL_API  bool Run_LocateGapregions(InsMeasureGaps *tool, ccInsImage inputimage, int thresh,
	int unionsize, int areathre, int Ifcountleft, int Ifcountright,cv::Mat* LeftImage,cv::Mat* RightImage, 
	ccInsRectangle& LeftROI, ccInsRectangle& RightROI) {
	//【1】
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	//【2】
	vector<cv::Mat> imagesoutput;
	vector<cv::Rect> roisoutput;

	int flag = tool->LocateGapregions(imageinput,  thresh,  unionsize,  areathre,  Ifcountleft,  Ifcountright, imagesoutput, roisoutput);
	//【3】
	if (imagesoutput.size()==0) {
		return false;
	}
	else {
		*LeftImage = imagesoutput[0].clone();
		*RightImage = imagesoutput[1].clone();
		//
		LeftROI.X = roisoutput[0].x;
		LeftROI.Y = roisoutput[0].y;
		LeftROI.Width = roisoutput[0].width;
		LeftROI.Height = roisoutput[0].height;
		//
		RightROI.X = roisoutput[1].x;
		RightROI.Y = roisoutput[1].y;
		RightROI.Width = roisoutput[1].width;
		RightROI.Height = roisoutput[1].height;
		//
		return true;
	}
}



extern "C" DLL_API  bool FindParabolaMinimumIndex(float* data, int datasize, int& minIndex) {
	int N = datasize;
	if (N < 3) return false;  // 不能拟合

	// 拟合 y = ax^2 + bx + c
	double sum_x = 0, sum_x2 = 0, sum_x3 = 0, sum_x4 = 0;
	double sum_y = 0, sum_xy = 0, sum_x2y = 0;

	for (int i = 0; i < N; ++i) {
		double x = i;
		double y = data[i];
		sum_x += x;
		sum_x2 += x * x;
		sum_x3 += x * x * x;
		sum_x4 += x * x * x * x;
		sum_y += y;
		sum_xy += x * y;
		sum_x2y += x * x * y;
	}

	double A[3][3] = {
		{sum_x4, sum_x3, sum_x2},
		{sum_x3, sum_x2, sum_x},
		{sum_x2, sum_x, double(N)}
	};

	double B[3] = { sum_x2y, sum_xy, sum_y };

	// 解线性方程组 A * coef = B
	// 用克拉默法则（或你喜欢的其他方法）求解
	auto Det3 = [](double m[3][3]) -> double {
		return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
			- m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
			+ m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
	};

	double A_det = Det3(A);
	if (std::abs(A_det) < 1e-6) return false;

	double A1[3][3] = { {B[0], A[0][1], A[0][2]},
					   {B[1], A[1][1], A[1][2]},
					   {B[2], A[2][1], A[2][2]} };
	double A2[3][3] = { {A[0][0], B[0], A[0][2]},
					   {A[1][0], B[1], A[1][2]},
					   {A[2][0], B[2], A[2][2]} };
	double A3[3][3] = { {A[0][0], A[0][1], B[0]},
					   {A[1][0], A[1][1], B[1]},
					   {A[2][0], A[2][1], B[2]} };

	double a = Det3(A1) / A_det;
	double b = Det3(A2) / A_det;
	double c = Det3(A3) / A_det;

	// 判断抛物线极值类型
	if (a <= 0) return false;  // 极大值或平坦，无极小值

	// 极小值位置：x = -b / (2a)
	double x_min = -b / (2 * a);
	if (x_min < 0 || x_min >= N) return false;  // 不在有效区间内

	minIndex = static_cast<int>(std::round(x_min));
	return true;
}
