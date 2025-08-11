#include"pch.h"
#include"ColorHistogram.h"
#include"LicenseChecker.h"


#ifdef INSCOLOR_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif





extern "C" RUNTYPE  CreateColorHistogramToolInstance(ColorHistogramTool *& histogramtool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	histogramtool = new ColorHistogramTool();
	//
	return res;
}




extern "C" DLL_API void DestroyColorHistogramToolInstance(ColorHistogramTool *histogramtool) {
	if (histogramtool != nullptr) {
		delete histogramtool;
	}
	histogramtool = nullptr;
}




extern "C" DLL_API bool RunColorHistogramTool(ColorHistogramTool *histogramtool, ccInsImage ImageInput,
	double& maxGrayval_r, double& minGrayval_r,double& sumGrayval_r, double& meanGrayval_r, double& medianGrayval_r, double& matrixNorm_r,
	double& squareDeviation_r, double& standardDeviation_r, int *& grayvalCount_r,double *& accumulativetotalPercent_r, int& maplength_r, 
	double& maxGrayval_g, double& minGrayval_g, double& sumGrayval_g, double& meanGrayval_g, double& medianGrayval_g, double& matrixNorm_g,
	double& squareDeviation_g, double& standardDeviation_g, int *& grayvalCount_g, double *& accumulativetotalPercent_g, int& maplength_g, 
	double& maxGrayval_b, double& minGrayval_b, double& sumGrayval_b, double& meanGrayval_b, double& medianGrayval_b, double& matrixNorm_b,
	double& squareDeviation_b, double& standardDeviation_b, int *& grayvalCount_b, double *& accumulativetotalPercent_b, int& maplength_b) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	maplength_r = 0;
	maplength_g = 0;
	maplength_b = 0;
	//
	int* r_map_V;
	int* g_map_V;
	int* b_map_V;
	vector<int> grayvalCount_V_r;
	vector<int> grayvalCount_V_g;
	vector<int> grayvalCount_V_b;
	vector<double> accumulativetotalPercent_V_r;
	vector<double> accumulativetotalPercent_V_g;
	vector<double> accumulativetotalPercent_V_b;
	//
	bool flag1;
	if (matimage.type() == CV_8UC3) {
		flag1 = histogramtool->RunHistogram(matimage, r_map_V, g_map_V,b_map_V);
		//
		flag1 = histogramtool->CalcHistogramInformations(r_map_V, maxGrayval_r, minGrayval_r,
			sumGrayval_r, meanGrayval_r, medianGrayval_r, matrixNorm_r,
			squareDeviation_r, standardDeviation_r, grayvalCount_V_r, accumulativetotalPercent_V_r);
		//
		flag1 = histogramtool->CalcHistogramInformations(g_map_V, maxGrayval_g, minGrayval_g,
			sumGrayval_g, meanGrayval_g, medianGrayval_g, matrixNorm_g,
			squareDeviation_g, standardDeviation_g, grayvalCount_V_g, accumulativetotalPercent_V_g);
		//
		flag1 = histogramtool->CalcHistogramInformations(b_map_V, maxGrayval_b, minGrayval_b,
			sumGrayval_b, meanGrayval_b, medianGrayval_b, matrixNorm_b,
			squareDeviation_b, standardDeviation_b, grayvalCount_V_b, accumulativetotalPercent_V_b);
	}
	else {
		return false;
	}

	//
	if (r_map_V != nullptr) {
		free(r_map_V);
		r_map_V = nullptr;
	}
	if (g_map_V != nullptr) {
		free(g_map_V);
		g_map_V = nullptr;
	}
	if (b_map_V != nullptr) {
		free(b_map_V);
		b_map_V = nullptr;
	}
	//
	if (flag1 == 1) {
		//
		maplength_r = grayvalCount_V_r.size();
		grayvalCount_r = new int[maplength_r];
		accumulativetotalPercent_r = new double[maplength_r];
		for (int i = 0; i < maplength_r; i++) {
			grayvalCount_r[i] = grayvalCount_V_r[i];
			accumulativetotalPercent_r[i] = accumulativetotalPercent_V_r[i];
		}
		//
		maplength_g = grayvalCount_V_g.size();
		grayvalCount_g = new int[maplength_g];
		accumulativetotalPercent_g = new double[maplength_g];
		for (int i = 0; i < maplength_g; i++) {
			grayvalCount_g[i] = grayvalCount_V_g[i];
			accumulativetotalPercent_g[i] = accumulativetotalPercent_V_g[i];
		}
		//
		maplength_b = grayvalCount_V_b.size();
		grayvalCount_b = new int[maplength_b];
		accumulativetotalPercent_b = new double[maplength_b];
		for (int i = 0; i < maplength_b; i++) {
			grayvalCount_b[i] = grayvalCount_V_b[i];
			accumulativetotalPercent_b[i] = accumulativetotalPercent_V_b[i];
		}
		return true;
	}
	return false;
}







extern "C" DLL_API bool RunColorHistogramTool_nomask(ColorHistogramTool *histogramtool, ccInsImage ImageInput,
	double& maxGrayval_r, double& minGrayval_r, double& sumGrayval_r, double& meanGrayval_r, double& medianGrayval_r, double& matrixNorm_r,
	double& squareDeviation_r, double& standardDeviation_r, int *& grayvalCount_r, double *& accumulativetotalPercent_r, int& maplength_r,
	double& maxGrayval_g, double& minGrayval_g, double& sumGrayval_g, double& meanGrayval_g, double& medianGrayval_g, double& matrixNorm_g,
	double& squareDeviation_g, double& standardDeviation_g, int *& grayvalCount_g, double *& accumulativetotalPercent_g, int& maplength_g,
	double& maxGrayval_b, double& minGrayval_b, double& sumGrayval_b, double& meanGrayval_b, double& medianGrayval_b, double& matrixNorm_b,
	double& squareDeviation_b, double& standardDeviation_b, int *& grayvalCount_b, double *& accumulativetotalPercent_b, int& maplength_b) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	maplength_r = 0;
	maplength_g = 0;
	maplength_b = 0;
	//
	int* r_map_V;
	int* g_map_V;
	int* b_map_V;
	vector<int> grayvalCount_V_r;
	vector<int> grayvalCount_V_g;
	vector<int> grayvalCount_V_b;
	vector<double> accumulativetotalPercent_V_r;
	vector<double> accumulativetotalPercent_V_g;
	vector<double> accumulativetotalPercent_V_b;
	//
	bool flag1;
	if (matimage.type() == CV_8UC3) {
		flag1 = histogramtool->RunHistogram_nomask(matimage, r_map_V, g_map_V, b_map_V);
		//
		flag1 = histogramtool->CalcHistogramInformations(r_map_V, maxGrayval_r, minGrayval_r,
			sumGrayval_r, meanGrayval_r, medianGrayval_r, matrixNorm_r,
			squareDeviation_r, standardDeviation_r, grayvalCount_V_r, accumulativetotalPercent_V_r);
		//
		flag1 = histogramtool->CalcHistogramInformations(g_map_V, maxGrayval_g, minGrayval_g,
			sumGrayval_g, meanGrayval_g, medianGrayval_g, matrixNorm_g,
			squareDeviation_g, standardDeviation_g, grayvalCount_V_g, accumulativetotalPercent_V_g);
		//
		flag1 = histogramtool->CalcHistogramInformations(b_map_V, maxGrayval_b, minGrayval_b,
			sumGrayval_b, meanGrayval_b, medianGrayval_b, matrixNorm_b,
			squareDeviation_b, standardDeviation_b, grayvalCount_V_b, accumulativetotalPercent_V_b);
	}
	else {
		return false;
	}

	//
	if (r_map_V != nullptr) {
		free(r_map_V);
		r_map_V = nullptr;
	}
	if (g_map_V != nullptr) {
		free(g_map_V);
		g_map_V = nullptr;
	}
	if (b_map_V != nullptr) {
		free(b_map_V);
		b_map_V = nullptr;
	}
	//
	if (flag1 == 1) {
		//
		maplength_r = grayvalCount_V_r.size();
		grayvalCount_r = new int[maplength_r];
		accumulativetotalPercent_r = new double[maplength_r];
		for (int i = 0; i < maplength_r; i++) {
			grayvalCount_r[i] = grayvalCount_V_r[i];
			accumulativetotalPercent_r[i] = accumulativetotalPercent_V_r[i];
		}
		//
		maplength_g = grayvalCount_V_g.size();
		grayvalCount_g = new int[maplength_g];
		accumulativetotalPercent_g = new double[maplength_g];
		for (int i = 0; i < maplength_g; i++) {
			grayvalCount_g[i] = grayvalCount_V_g[i];
			accumulativetotalPercent_g[i] = accumulativetotalPercent_V_g[i];
		}
		//
		maplength_b = grayvalCount_V_b.size();
		grayvalCount_b = new int[maplength_b];
		accumulativetotalPercent_b = new double[maplength_b];
		for (int i = 0; i < maplength_b; i++) {
			grayvalCount_b[i] = grayvalCount_V_b[i];
			accumulativetotalPercent_b[i] = accumulativetotalPercent_V_b[i];
		}
		return true;
	}
	return false;
}