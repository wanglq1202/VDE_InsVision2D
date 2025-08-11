#include"pch.h"
#include"Ins16rangeHistogram.h"
#include"LicenseChecker.h"






extern "C" DLL_API RUNTYPE Create16rangeHistogramToolInstance(Ins16rangeHistogramTool *& histogramtool) {
	RUNTYPE res = LicenseChecker::Have3DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	histogramtool = new Ins16rangeHistogramTool();
	//
	return res;
	
}




extern "C" DLL_API void Destroy16rangeHistogramToolInstance(Ins16rangeHistogramTool *histogramtool) {
	if (histogramtool != nullptr) {
		delete histogramtool;
	}
	histogramtool = nullptr;
}




extern "C" DLL_API bool Run16rangeHistogramTool_mask(Ins16rangeHistogramTool *histogramtool, ccInsImage ImageInput, ccInsImage ImageMask, double& maxGrayval, double& minGrayval,
	double& sumGrayval, double& meanGrayval, double& medianGrayval, double& matrixNorm,
	double& squareDeviation, double& standardDeviation, int *& grayvalCount,
	double *& accumulativetotalPercent, int& maplength) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	cv::Mat matimagemask = transMyImagetoMat(ImageMask);
	maplength = 0;
	//
	int* map_V;
	vector<int> grayvalCount_V;
	vector<double> accumulativetotalPercent_V;
	//
	bool flag1;
	flag1 = histogramtool->RunHistogram_16range(matimage, matimagemask, map_V);
	flag1 = histogramtool->CalcHistogramInformations_16grey(map_V, maxGrayval, minGrayval,
		sumGrayval, meanGrayval, medianGrayval, matrixNorm,
		squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);

	//
	if (map_V != nullptr) {
		free(map_V);
	}
	map_V = nullptr;
	//
	if (flag1 == 1) {
		maplength = grayvalCount_V.size();
		//
		grayvalCount = new int[maplength];
		accumulativetotalPercent = new double[maplength];
		for (int i = 0; i < maplength; i++) {
			grayvalCount[i] = grayvalCount_V[i];
			accumulativetotalPercent[i] = accumulativetotalPercent_V[i];
		}
		return true;
	}
	return false;
}







extern "C" DLL_API bool  Run16rangeHistogramTool_nomask(Ins16rangeHistogramTool *histogramtool, ccInsImage ImageInput, ccInsImage ImageMask, double& maxGrayval, double& minGrayval,
	double& sumGrayval, double& meanGrayval, double& medianGrayval, double& matrixNorm,
	double& squareDeviation, double& standardDeviation, int *& grayvalCount,
	double *& accumulativetotalPercent, int& maplength) {
	//
	cv::Mat matimage = transMyImagetoMat(ImageInput);
	cv::Mat matimagemask = transMyImagetoMat(ImageMask);
	maplength = 0;
	//

	int* map_V;
	vector<int> grayvalCount_V;
	vector<double> accumulativetotalPercent_V;
	bool flag1;
	flag1 = histogramtool->RunHistogram_16range_nomask(matimage, matimagemask, map_V);
	flag1 = histogramtool->CalcHistogramInformations_16grey(map_V, maxGrayval, minGrayval,
		sumGrayval, meanGrayval, medianGrayval, matrixNorm,
		squareDeviation, standardDeviation, grayvalCount_V, accumulativetotalPercent_V);
	//
	if (map_V != nullptr) {
		free(map_V);
	}
	map_V = nullptr;
	//
	if (flag1 == 1) {
		maplength = grayvalCount_V.size();
		//
		grayvalCount = new int[maplength];
		accumulativetotalPercent = new double[accumulativetotalPercent_V.size()];
		for (int i = 0; i < maplength; i++) {
			grayvalCount[i] = grayvalCount_V[i];
			accumulativetotalPercent[i] = accumulativetotalPercent_V[i];
		}
		return true;
	}

	return false;
}


