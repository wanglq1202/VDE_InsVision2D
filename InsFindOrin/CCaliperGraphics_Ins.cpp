#include"pch.h"
#include "CCaliperGraphics_Ins.h"
#include "Generic.h"
//
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#define halfPI 1.5707963285
#define onehalfPI 4.7123889855

//返回从大到小排第（sort）的值在v中的索引
int findSortIndex(vector<double> v, int sort) {
	if (sort<0 || sort>v.size() - 1 || v.size()==0) {
		return -1;
	}
	//查找排序第sort的值
	int sort1 = v.size() - sort - 1;
	vector<double> v1(v);
	for (int i = v1.size() - 1; i >= sort1; i--) {
		for (int j = 0; j < i; j++) {
			if (v1[j] > v1[j + 1]) {
				double temp = v1[j];
				v1[j] = v1[j + 1];
				v1[j + 1] = temp;
			}
		}
	}
	double value = v1[sort1];
	//算value在v中的索引
	for (int i = 0; i < v.size(); i++) {
		if (abs(v[i] - value) < 0.0000001) {
			return i;
		}
	}
	return -1;
}


// 比较函数：根据 vector 中的值进行比较
bool compareIndices(const std::pair<int, double>& a, const std::pair<int, double>& b) {
	return a.second > b.second;
}

// 返回从大到小排序的索引号
std::vector<int> sortIndices(const std::vector<double>& v) {
	// 创建一个包含索引和对应值的 pair vector
	std::vector<std::pair<int, double>> indexValuePairs(v.size());
	for (int i = 0; i < v.size(); ++i) {
		indexValuePairs[i] = std::make_pair(i, v[i]);
	}
	// 对 indexValuePairs 按照值从大到小排序
	std::sort(indexValuePairs.begin(), indexValuePairs.end(), compareIndices);
	// 提取排序后的索引
	std::vector<int> sortedIndices(v.size());
	for (int i = 0; i < v.size(); ++i) {
		sortedIndices[i] = indexValuePairs[i].first;
	}
	return sortedIndices;
}





//构建caliper的滤波核：一维高斯的一阶导的负值
cv::Mat createCaliperKernel(int KernalSize) {
	cv::Mat kernel = cv::Mat::zeros(1, KernalSize, CV_64F);
	// 计算高斯分布的每个位置的值并赋给滤波核
	for (int i = 0; i < KernalSize/2; ++i) {
		kernel.at<double>(0, i) = -1;
	}
	for (int i = KernalSize / 2+1; i < KernalSize; ++i) {
		kernel.at<double>(0, i) = 1;
	}
	return kernel;
}

vector<double> createCaliperKernel_v(int KernalSize) {
	vector<double> kernel(KernalSize, 0);
	// 计算高斯分布的每个位置的值并赋给滤波核
	for (int i = 0; i < KernalSize / 2; ++i) {
		kernel[i] = -1;
	}
	for (int i = KernalSize / 2 + 1; i < KernalSize; ++i) {
		kernel[i] = 1;
	}
	return kernel;
}



//【1】
CCalipers_Ins::CCalipers_Ins()
{
	//运行参数
	m_dMeasureLength1 = 20;
	m_dMeasureLength2 = 10;
	m_dSigma = 1;
	m_nThreshold = 5;
	m_nPolarity = 3;
	//边缘对参数
	m_nIfEdgePair = 0;
	m_nEdgePairWidthThreshold = 10;
	m_nEdgePair0Translation_caliper = 0;
	m_nEdgePair1Translation_caliper = 0;
	//当前卡尺信息
	m_nCaliperCenterx = 0;
	m_nCaliperCentery = 0;
	m_nCaliperAngle = 0;
	//////【0608新增】
    //[打分相关：启动哪个打分函数]
    //单边缘计分
	m_ScoreFunctions = {};
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = {};
	//
	int kernalsize = 2 * (m_dSigma / 2) + 1;
	if (kernalsize<3) {
		kernalsize = 3;
	}
	this->kernal = createCaliperKernel(kernalsize);
	this->kernal_v = createCaliperKernel_v(kernalsize);
	//
	kernalsize = 3;
	this->kernal3 = createCaliperKernel(kernalsize);
	this->kernal3_v = createCaliperKernel_v(kernalsize);

	//[返回的最大点数]
	m_nMaxPointsnum = 1;
	//
	calipersInputins = ccInsSearchRegion();
}

CCalipers_Ins::CCalipers_Ins(ParamNamesCaliper_Ins ParamNamesCaliper)
{
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsNum;i++) {
		m_ScoreFunctions.push_back(ParamNamesCaliper.ScoreFunctions[i]);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesCaliper.ScoreFunctionsPair[i]);
	}
	//
	int kernalsize = 2 * (m_dSigma / 2) + 1;
	if (kernalsize < 3) {
		kernalsize = 3;
	}
	this->kernal = createCaliperKernel(kernalsize);
	this->kernal_v = createCaliperKernel_v(kernalsize);
	//
	kernalsize = 3;
	this->kernal3 = createCaliperKernel(kernalsize);
	this->kernal3_v = createCaliperKernel_v(kernalsize);

	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//
	calipersInputins = ccInsSearchRegion();
}








bool CCalipers_Ins::set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
	double Width_SearchLengths, double Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//////【0608新增】
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsNum; i++) {
		m_ScoreFunctions.push_back(ParamNamesCaliper.ScoreFunctions[i]);
	}
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair.clear();
	for (int i = 0; i < ParamNamesCaliper.ScoreFunctionsPairNum; i++) {
		m_ScoreFunctionsPair.push_back(ParamNamesCaliper.ScoreFunctionsPair[i]);
	}
	//
	int kernalsize = 2 * (m_dSigma / 2) + 1;
	if (kernalsize < 3) {
		kernalsize = 3;
	}
	this->kernal = createCaliperKernel(kernalsize);
	this->kernal_v = createCaliperKernel_v(kernalsize);
	//
	kernalsize = 3;
	this->kernal3 = createCaliperKernel(kernalsize);
	this->kernal3_v = createCaliperKernel_v(kernalsize);

	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//外边传入的卡尺信息
	calipersInputins.CenterX = CenterXs;
	calipersInputins.CenterY = CenterYs;
	calipersInputins.Angle = Angles;
	calipersInputins.Height_Projection = Height_Projections;
	calipersInputins.Width_SearchLength = Width_SearchLengths;
	return true;
}









bool CCalipers_Ins::set_parameters_cc(ccParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
	double Width_SearchLengths, double Height_Projections) {
	//运行参数
	m_dMeasureLength1 = ParamNamesCaliper.Width_SearchLength_caliper_Ins;
	m_dMeasureLength2 = ParamNamesCaliper.Height_Projection_caliper_Ins;
	m_dSigma = ParamNamesCaliper.Sigma_caliper_Ins;
	m_nThreshold = ParamNamesCaliper.Threshold_caliper_Ins;
	m_nPolarity = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	//边缘对参数
	m_nIfEdgePair = ParamNamesCaliper.IfEdgePair_caliper_Ins;
	m_nEdgePairWidthThreshold = ParamNamesCaliper.EdgePairWidthThreshold_caliper_Ins;
	m_nEdgePair0Translation_caliper = ParamNamesCaliper.EdgePair0Polarity_caliper_Ins;
	m_nEdgePair1Translation_caliper = ParamNamesCaliper.EdgePair1Polarity_caliper_Ins;
	//当前卡尺信息
	m_nCaliperCenterx = ParamNamesCaliper.CaliperCenterx_caliper_Ins;
	m_nCaliperCentery = ParamNamesCaliper.CaliperCentery_caliper_Ins;
	m_nCaliperAngle = ParamNamesCaliper.CaliperAngle_caliper_Ins;
	//////【0608新增】
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	m_ScoreFunctions = ParamNamesCaliper.ScoreFunctions;
	//边缘对相关（预留接口）
	m_ScoreFunctionsPair = ParamNamesCaliper.ScoreFunctionsPair;
	//
	int kernalsize = 2 * (m_dSigma / 2) + 1;
	if (kernalsize < 3) {
		kernalsize = 3;
	}
	this->kernal = createCaliperKernel(kernalsize);
	this->kernal_v = createCaliperKernel_v(kernalsize);
	//
	kernalsize = 3;
	this->kernal3 = createCaliperKernel(kernalsize);
	this->kernal3_v = createCaliperKernel_v(kernalsize);

	//[返回的最大点数]
	m_nMaxPointsnum = ParamNamesCaliper.MaxPointsnum;
	//外边传入的卡尺信息
	calipersInputins.CenterX = CenterXs;
	calipersInputins.CenterY = CenterYs;
	calipersInputins.Angle = Angles;
	calipersInputins.Height_Projection = Height_Projections;
	calipersInputins.Width_SearchLength = Width_SearchLengths;
	return true;
}












//【3】
bool CCalipers_Ins::IsPointInCircle(cv::Point2d pdCenter, cv::Point2d pdPoint)
{
	return  GetPPDistance(pdCenter, pdPoint) <= m_nCircleSize;
}



//【9】创建单个卡尺，获取单组点集
//dAngle为弧度
void CCalipers_Ins::CreateCaliper(cv::Point2d pdCenter, double dAngle) {
	//保存卡尺

	CaliperResult = InsRectangleAffine(pdCenter, cv::Size2f(m_dMeasureLength1, m_dMeasureLength2), dAngle);
}




void CCalipers_Ins::run(cv::Mat& ImageInput, cv::Point2d pdCenter, double dAngle) {
	double start, time1, time2, time3, time4;
	start = static_cast<double>(cv::getTickCount());



	EdgePoints_Posi.clear();
	EdgePoints_Nega.clear();
	//
	//
	EdgePointsAll.clear();
	ContrastsAll.clear();
	PositionsAll.clear();
	PositionXsAll.clear();
	PositionYsAll.clear();
	//单边缘打分
	ScoresConstrastAll.clear();
	ScoresPositionAll.clear();
	ScoresPositionNegAll.clear();
	ScoresPositionPosiAll.clear();
	//边缘对相关（预留接口）
	ScoresPositionPairAll.clear();
	ScoresPositionPairNegAll.clear();
	ScoresPositionPairPosiAll.clear();
	ScoresSizeDiffPairAll.clear();
	ScoresSizePairAll.clear();
	//ScoresSizeDiffPairAsymAll.clear();
	//ScoresStrobePairAll.clear();
	//
	ScoresAll.clear();
	IfEdgeSelected.clear();

	//将角度矫正成逆时针0~360
	dAngle = - dAngle;
	if (dAngle<0) {
		dAngle = PI*2 + dAngle;
	}



	//找点
	//CreateCaliper(pdCenter, dAngle);
	this->CaliperResult = InsRectangleAffine(pdCenter, cv::Size2f(m_dMeasureLength1, m_dMeasureLength2), dAngle);
	FindPoint(ImageInput,pdCenter, dAngle);
	//计算卡尺主轴的起始点
	cv::Point2d caliperstartpoint = cv::Point2d(pdCenter.x - cos(-dAngle) * 0.5 * m_dMeasureLength1,pdCenter.y - sin(-dAngle) * 0.5 * m_dMeasureLength1);

	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//
	float halfMeasureLength1 = 0.5*m_dMeasureLength1;
	if (m_nIfEdgePair == 0) {
		//【1】搜索单边缘
		if (m_nPolarity == 1) {
			//正极性
			if (EdgePoints_Posi.size() == 0) {
				return;
			}
			else {
				////选择对比度最大的点
				//int indexMax = FindABSMaxIndex(EdgeGradient_Posi);
				//EdgePoints.push_back(EdgePoints_Posi[indexMax]);
				//PositionXs.push_back(EdgePoints_Posi[indexMax].x);
				//PositionYs.push_back(EdgePoints_Posi[indexMax].y);
				//Contrasts.push_back(EdgeGradient_Posi[indexMax]);
				//Positions.push_back(distance_pp(EdgePoints_Posi[indexMax],m_pdStart));
				//
				for (int a = 0; a < EdgePoints_Posi.size(); a++) {
					EdgePointsAll.push_back(EdgePoints_Posi[a]);
					PositionXsAll.push_back(EdgePoints_Posi[a].x);
					PositionYsAll.push_back(EdgePoints_Posi[a].y);
					ContrastsAll.push_back(EdgeGradient_Posi[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], m_pdStart) - halfMeasureLength1);
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Posi[a]) / 255);
					ScoresPositionAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Posi[a], pdCenter) / halfMeasureLength1));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / m_dMeasureLength1);
					ScoresPositionPosiAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / m_dMeasureLength1));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresPositionPairPosiAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					//ScoresSizeDiffPairAsymAll.push_back(1);
					//ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size(); index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp == 0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
					}

				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Posi.size(), 0);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Posi.size()); a++) {
					int indextemp = findSortIndex(ScoresAll, a);
					//
					if (indextemp != -1) {
						IfEdgeSelected[indextemp] = 1;
					}
				}


			}
		}
		else if (m_nPolarity == 2) {
			//负极性
			if (EdgePoints_Nega.size() == 0) {
				return;
			}
			else {
				for (int a = 0; a < EdgePoints_Nega.size(); a++) {
					EdgePointsAll.push_back(EdgePoints_Nega[a]);
					PositionXsAll.push_back(EdgePoints_Nega[a].x);
					PositionYsAll.push_back(EdgePoints_Nega[a].y);
					ContrastsAll.push_back(EdgeGradient_Nega[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Nega[a], m_pdStart) - halfMeasureLength1);
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Nega[a]) / 255);
					ScoresPositionAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Nega[a], pdCenter) / halfMeasureLength1));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Nega[a], caliperstartpoint) / m_dMeasureLength1);
					ScoresPositionPosiAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Nega[a], caliperstartpoint) / m_dMeasureLength1));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresPositionPairPosiAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					//ScoresSizeDiffPairAsymAll.push_back(1);
					//ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size(); index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							//对比度
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							//头部优先
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							//尾部优先
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							//中部优先
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp == 0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
					}

				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Nega.size(), 0);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Nega.size()); a++) {
					int indextemp = findSortIndex(ScoresAll, a);
					//
					if (indextemp != -1) {
						IfEdgeSelected[indextemp] = 1;
					}
				}

			}
		}
		else {
			//全选
			if (EdgePoints_Posi.size() == 0) {
				return;
			}
			else {
				for (int a = 0; a < EdgePoints_Posi.size(); a++) {
					EdgePointsAll.push_back(EdgePoints_Posi[a]);
					PositionXsAll.push_back(EdgePoints_Posi[a].x);
					PositionYsAll.push_back(EdgePoints_Posi[a].y);
					ContrastsAll.push_back(EdgeGradient_Posi[a]);
					PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], m_pdStart) - halfMeasureLength1);
					//【0607】新增打分函数
					ScoresConstrastAll.push_back(abs(EdgeGradient_Posi[a]) / 255);
					ScoresPositionAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Posi[a], pdCenter) / halfMeasureLength1));
					ScoresPositionNegAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / m_dMeasureLength1);
					ScoresPositionPosiAll.push_back(1. - (insmathobject.distancepointpoint(EdgePoints_Posi[a], caliperstartpoint) / m_dMeasureLength1));
					//边缘对相关（预留接口）
					ScoresPositionPairAll.push_back(1);
					ScoresPositionPairNegAll.push_back(1);
					ScoresPositionPairPosiAll.push_back(1);
					ScoresSizeDiffPairAll.push_back(1);
					ScoresSizePairAll.push_back(1);
					//ScoresSizeDiffPairAsymAll.push_back(1);
					//ScoresStrobePairAll.push_back(1);
					//计算最终得分
					double scoretemp = 1.;
					int scorenumtemp = 0;
					for (int index = 0; index < this->m_ScoreFunctions.size(); index++) {
						if (this->m_ScoreFunctions[index] == 0) {
							scoretemp *= ScoresConstrastAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 3) {
							scoretemp *= ScoresPositionPosiAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 1) {
							scoretemp *= ScoresPositionNegAll.back();
							scorenumtemp++;
							continue;
						}
						if (this->m_ScoreFunctions[index] == 2) {
							scoretemp *= ScoresPositionAll.back();
							scorenumtemp++;
							continue;
						}
					}
					if (scorenumtemp == 0) {
						ScoresAll.push_back(0);
					}
					else {
						ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
					}
				}
				//【0608】根据打分函数和输出最大点数返回选中点
				IfEdgeSelected = vector<double>((int)EdgePoints_Posi.size(), 0);
				//
				std::vector<int>  sortindexes = sortIndices(ScoresAll);
				for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePoints_Posi.size()); a++) {
					if (ScoresAll[sortindexes[a]] > 1e-8) {
						IfEdgeSelected[sortindexes[a]] = 1;
					}
				}

			}
		}
	}
	else {
	    //边缘0可能的取值
		vector<cv::Point2d> EdgePoints_Pair0;      //边缘0取点信息
		vector<double> EdgeGradient_Pair0;         //边缘1取点信息
		vector<int> Edgeindex_Pair0;
		//
		if (m_nEdgePair0Translation_caliper==3) {
			//任意极性
			EdgePoints_Pair0 = EdgePoints_Posi;
			EdgeGradient_Pair0 = EdgeGradient_Posi;
			for (int i = 0; i < EdgePoints_Pair0.size(); i++) {
				Edgeindex_Pair0.push_back(i);
			}
		}
		else if (m_nEdgePair0Translation_caliper == 1) {
			//正极性
			for (int i = 0; i < EdgeGradient_Posi.size(); i++) {
				if (EdgeGradient_Posi[i] > 0) {
					EdgePoints_Pair0.push_back(EdgePoints_Posi[i]);
					EdgeGradient_Pair0.push_back(EdgeGradient_Posi[i]);
					Edgeindex_Pair0.push_back(i);
				}
			}
		}
		else if (m_nEdgePair0Translation_caliper == 2) {
			//负极性
			for (int i = 0; i < EdgeGradient_Posi.size(); i++) {
				if (EdgeGradient_Posi[i] < 0) {
					EdgePoints_Pair0.push_back(EdgePoints_Posi[i]);
					EdgeGradient_Pair0.push_back(EdgeGradient_Posi[i]);
					Edgeindex_Pair0.push_back(i);
				}
			}
		}
		//边缘1可能的取值
		vector<cv::Point2d> EdgePoints_Pair1;      //边缘0取点信息
		vector<double> EdgeGradient_Pair1;         //边缘1取点信息
		vector<int> Edgeindex_Pair1;
		if (m_nEdgePair1Translation_caliper == 3) {
			//任意极性
			EdgePoints_Pair1 = EdgePoints_Posi;
			EdgeGradient_Pair1 = EdgeGradient_Posi;
			for (int i = 0; i < EdgePoints_Pair1.size(); i++) {
				Edgeindex_Pair1.push_back(i);
			}
		}
		else if (m_nEdgePair1Translation_caliper == 1) {
			//正极性
			for (int i = 0; i < EdgeGradient_Posi.size(); i++) {
				if (EdgeGradient_Posi[i] > 0) {
					EdgePoints_Pair1.push_back(EdgePoints_Posi[i]);
					EdgeGradient_Pair1.push_back(EdgeGradient_Posi[i]);
					Edgeindex_Pair1.push_back(i);
				}
			}
		}
		else if (m_nEdgePair1Translation_caliper == 2) {
			//负极性
			for (int i = 0; i < EdgeGradient_Posi.size(); i++) {
				if (EdgeGradient_Posi[i] < 0) {
					EdgePoints_Pair1.push_back(EdgePoints_Posi[i]);
					EdgeGradient_Pair1.push_back(EdgeGradient_Posi[i]);
					Edgeindex_Pair1.push_back(i);
				}
			}
		}
		//获取所有边缘对的排列组合
		EdgePairs.clear();
		vector<double> ditancesdiff;
		for (int i = 0; i < EdgePoints_Pair0.size();i++) {
			for (int j = 0; j < EdgePoints_Pair1.size(); j++) {
				if (insmathobject.distancepointpoint(EdgePoints_Pair0[i], EdgePoints_Pair1[j])>1e-2 && abs(EdgeGradient_Pair0[i]- EdgeGradient_Pair1[j])>1e-2) {
					EdgePair ep;
					ep.indexEdge0 = min(Edgeindex_Pair0[i], Edgeindex_Pair1[j]);
					ep.indexEdge1 = max(Edgeindex_Pair0[i], Edgeindex_Pair1[j]);
					//
					int flagtemp = 1;
					//
					if (EdgePairs.size()>0) {
						for (auto tempelement : EdgePairs) {
							if (ep.indexEdge0 == tempelement.indexEdge0 && ep.indexEdge1 == tempelement.indexEdge1) {
								flagtemp = 0;
								break;
							}
						}
					}
					//
					if (flagtemp==0) {
						continue;
					}
					//
					ep.center = 0.5*(EdgePoints_Pair0[i]+ EdgePoints_Pair1[j]);
					ep.distance = insmathobject.distancepointpoint(EdgePoints_Pair0[i], EdgePoints_Pair1[j]);
					EdgePairs.push_back(ep);
					//
					ditancesdiff.push_back(abs(ep.distance-this->m_nEdgePairWidthThreshold));
				}
			}
		}
		//



		//
		//存储所有Edge
		for (int a = 0; a < EdgePoints_Posi.size(); a++) {
			EdgePointsAll.push_back(EdgePoints_Posi[a]);
			PositionXsAll.push_back(EdgePoints_Posi[a].x);
			PositionYsAll.push_back(EdgePoints_Posi[a].y);
			ContrastsAll.push_back(EdgeGradient_Posi[a]);
			PositionsAll.push_back(insmathobject.distancepointpoint(EdgePoints_Posi[a], m_pdStart) - halfMeasureLength1);
		}
		//获取所有边缘对的Score
		if (EdgePairs.size() == 0) {
			return;
		}
		else {
			//double maxdiff = *max_element(ditancesdiff.begin(), ditancesdiff.end());
			//double mindiff = *min_element(ditancesdiff.begin(), ditancesdiff.end());
			//
			for (int a = 0; a < EdgePairs.size(); a++) {
				//打分函数
				//单边缘相关（预留接口）
				//ScoresConstrastAll.push_back(1);
				ScoresPositionAll.push_back(1);
				ScoresPositionNegAll.push_back(1);
				ScoresPositionPosiAll.push_back(1);
				//边缘对相关
				ScoresConstrastAll.push_back((abs(EdgeGradient_Posi[EdgePairs[a].indexEdge0])+ abs(EdgeGradient_Posi[EdgePairs[a].indexEdge1]))/ 255);
				cv::Point2d pcenterpair = 0.5*(EdgePoints_Posi[EdgePairs[a].indexEdge0] + EdgePoints_Posi[EdgePairs[a].indexEdge0]);
				ScoresPositionPairAll.push_back(1. - (insmathobject.distancepointpoint(pcenterpair, pdCenter) / halfMeasureLength1));
				ScoresPositionPairNegAll.push_back(insmathobject.distancepointpoint(pcenterpair, caliperstartpoint) / m_dMeasureLength1);
				ScoresPositionPairPosiAll.push_back(1. - (insmathobject.distancepointpoint(pcenterpair, caliperstartpoint) / m_dMeasureLength1));
				ScoresSizeDiffPairAll.push_back(ditancesdiff [a]/ this->m_nEdgePairWidthThreshold);
				ScoresSizePairAll.push_back(max(0.0, 1. - ditancesdiff[a] / this->m_nEdgePairWidthThreshold));
				//ScoresSizeDiffPairAsymAll.push_back(1);
				//ScoresStrobePairAll.push_back(1);
				//计算最终得分
				double scoretemp = 1.;
				int scorenumtemp = 0;
				for (int index = 0; index < this->m_ScoreFunctionsPair.size(); index++) {
					if (this->m_ScoreFunctionsPair[index] == 0) {
						scoretemp *= ScoresConstrastAll.back();
						scorenumtemp++;
						continue;
					}
					if (this->m_ScoreFunctionsPair[index] == 3) {
						scoretemp *= ScoresPositionPairPosiAll.back();
						scorenumtemp++;
						continue;
					}
					if (this->m_ScoreFunctionsPair[index] == 1) {
						scoretemp *= ScoresPositionPairNegAll.back();
						scorenumtemp++;
						continue;
					}
					if (this->m_ScoreFunctionsPair[index] == 2) {
						scoretemp *= ScoresPositionPairAll.back();
						scorenumtemp++;
						continue;
					}
					if (this->m_ScoreFunctionsPair[index] == 4) {
						scoretemp *= ScoresSizeDiffPairAll.back();
						scorenumtemp++;
						continue;
					}
					if (this->m_ScoreFunctionsPair[index] == 5) {
						scoretemp *= ScoresSizePairAll.back();
						scorenumtemp++;
						continue;
					}
				}
				if (scorenumtemp == 0) {
					ScoresAll.push_back(0);
				}
				else {
					ScoresAll.push_back(pow(scoretemp, (double)1 / scorenumtemp));
				}
			}
			//根据打分函数和输出最大点数返回选中的边缘对
			IfEdgeSelected = vector<double>((int)EdgePairs.size(), 0);
			//
			std::vector<int>  sortindexes = sortIndices(ScoresAll);
			for (int a = 0; a < min(this->m_nMaxPointsnum, (int)EdgePairs.size()); a++) {
				if (ScoresAll[sortindexes[a]]>1e-8) {
					IfEdgeSelected[sortindexes[a]] = 1;
				}
			}
		}
	}



	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

}


void CCalipers_Ins::run(cv::Mat& ImageInput) {
	run(ImageInput, cv::Point2d(m_nCaliperCenterx, m_nCaliperCentery), m_nCaliperAngle);
}




void CCalipers_Ins::FindPoint(cv::Mat& ImageInput, cv::Point2d pdCenter, double dAngle) {
	EdgePoints_Posi.clear();
	EdgeGradient_Posi.clear();
	EdgePoints_Nega.clear();
	EdgeGradient_Nega.clear();
	//
	m_vEdgesResult.clear();
	GetEndPointsOfLine(CaliperResult.center, dAngle, m_dMeasureLength1, m_pdStart, m_pdEnd);
	m_dK = GetLineSlope(m_pdStart, m_pdEnd);
	m_dB = m_pdStart.y - m_dK * m_pdStart.x;
	//
	if (m_nIfEdgePair == 0 && m_nPolarity == 1) {
		//正极性
		GetEdgeFromCaliper(ImageInput, Translationcaliper::Positive, Selection::All, dAngle);
	}
	else if (m_nIfEdgePair == 0 && m_nPolarity == 2) {
		//负极性
		GetEdgeFromCaliper(ImageInput, Translationcaliper::Negative, Selection::All, dAngle);
	}
	else {
		//任意极性
		GetEdgeFromCaliper(ImageInput, Translationcaliper::All, Selection::All, dAngle);
	}
}


/////【2】

int getMinindex(vector<double> tuple) {
	if (tuple.size() < 1) {
		return -1;
	}
	//
	int index = 0;
	double min = tuple[0];
	for (int i = 0; i < tuple.size(); i++) {
		if (tuple[i] < min) {
			min = tuple[i];
			index = i;
		}
	}
	return index;
}

double minvalue(vector<double> tuple) {
	double min = tuple[0];
	for (int i = 0; i < tuple.size();i++) {
		if (tuple[i] < min) {
			min = tuple[i];
		}
	}
	return min;
}

double maxvalue(vector<double> tuple) {
	double max = tuple[0];
	for (int i = 0; i < tuple.size(); i++) {
		if (tuple[i] > max) {
			max = tuple[i];
		}
	}
	return max;
}


void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy,Eigen:: Matrix<double, 2, 2> matrixtransform, double translationX, double translationY) {
	Eigen::Matrix<double, 2, 1> input = { inputPointx,inputPointy };
	Eigen::Matrix<double, 2, 1> transXY = { translationX,translationY };
	Eigen::Matrix<double, 2, 1> inputmapped = matrixtransform * input + transXY;
	outputPointx = inputmapped(0, 0);
	outputPointy = inputmapped(1, 0);

}

void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, Eigen::Matrix<double, 2, 2> matrixtransform, Eigen::Matrix<double, 2, 1> transXY) {
	Eigen::Matrix<double, 2, 1> input = { inputPointx,inputPointy };
	Eigen::Matrix<double, 2, 1> inputmapped = matrixtransform * input + transXY;
	outputPointx = inputmapped(0, 0);
	outputPointy = inputmapped(1, 0);
}


//bool filter_1d(Mat& ImageInput,Mat& ImageOutput,Mat& kernal ) {
//	ImageOutput = cv::Mat(ImageInput.size(), ImageInput.type(),Scalar(0));
//	//
//	for (int i = kernal.cols / 2; i < ImageInput.cols - kernal.cols / 2; i++) {
//		double graval = 0;
//		for (int j = -kernal.cols / 2; j <= kernal.cols / 2; j++) {
//			graval += ImageInput.at<float>(0, i + j)*kernal.at<double>(0, j + kernal.cols / 2);
//		}
//		ImageOutput.at<float>(0, i) = graval;
//	}
//	//
//	return true;
//}

bool filter_1d(float* ImageInput, float* ImageOutput, vector<double>& kernal,int sizeofImageInput) {
	int halfkernalsize = kernal.size() / 2;
	for (int i = halfkernalsize; i < sizeofImageInput - halfkernalsize; i++) {
		double graval = 0;
		for (int j = -halfkernalsize; j <= halfkernalsize; j++) {
			graval += ImageInput[i + j]*kernal[j + halfkernalsize];
		}
		ImageOutput[i] = graval/ halfkernalsize;
	}
	//
	return true;
}


// 三个值的一维数组拟合
void fitQuadraticCurve(const std::vector<double>& x, const std::vector<double>& y, double& vertexX, double& vertexY) {
	////【1】实现1
	//int n = x.size();
	//double a, b, c;
	//// 创建矩阵 A 和向量 b 用于最小二乘法
	//cv::Mat A(n, 3, CV_64F);
	//cv::Mat B(n, 1, CV_64F);
	//for (int i = 0; i < n; ++i) {
	//	A.at<double>(i, 0) = x[i] * x[i];
	//	A.at<double>(i, 1) = x[i];
	//	A.at<double>(i, 2) = 1.0;
	//	B.at<double>(i, 0) = y[i];
	//}
	//// 使用最小二乘法求解拟合曲线的系数
	//cv::Mat coefficients;
	//cv::solve(A, B, coefficients, cv::DECOMP_CHOLESKY);
	//// 提取拟合曲线的系数
	//a = coefficients.at<double>(0, 0);
	//b = coefficients.at<double>(1, 0);
	//c = coefficients.at<double>(2, 0);
	////
	//vertexX = -b / (2 * a);
	//vertexY = a * vertexX * vertexX + b * vertexX + c;
	//return;


	////【2】实现2
	int n = x.size();
	Eigen::MatrixXd A(n, 3);
	Eigen::VectorXd B(n);
	for (int i = 0; i < n; ++i) {
		A(i, 0) = x[i] * x[i];
		A(i, 1) = x[i];
		A(i, 2) = 1.0;
		B(i) = y[i];
	}
	Eigen::VectorXd result = A.colPivHouseholderQr().solve(B);
	double a = result(0);
	double b = result(1);
	double c = result(2);
	// 计算极值点坐标
	vertexX = -b / (2 * a);
	vertexY = a * vertexX * vertexX + b * vertexX + c;
	return;


	

}


//void fitQuadraticCurve(const std::vector<double>& x, const std::vector<double>& y, double& vertexX) {
//	//////【1】实现1
//	//int n = x.size();
//	//double a, b, c;
//	//// 创建矩阵 A 和向量 b 用于最小二乘法
//	//cv::Mat A(n, 3, CV_64F);
//	//cv::Mat B(n, 1, CV_64F);
//	//for (int i = 0; i < n; ++i) {
//	//	A.at<double>(i, 0) = x[i] * x[i];
//	//	A.at<double>(i, 1) = x[i];
//	//	A.at<double>(i, 2) = 1.0;
//	//	B.at<double>(i, 0) = y[i];
//	//}
//	//// 使用最小二乘法求解拟合曲线的系数
//	//cv::Mat coefficients;
//	//cv::solve(A, B, coefficients, cv::DECOMP_CHOLESKY);
//	//// 提取拟合曲线的系数
//	//a = coefficients.at<double>(0, 0);
//	//b = coefficients.at<double>(1, 0);
//	//c = coefficients.at<double>(2, 0);
//	////
//	//vertexX = -b / (2 * a);
//	//return;
//
//
//	//////【2】实现2
//	//int n = x.size();
//	//Eigen::MatrixXd A(n, 3);
//	//Eigen::VectorXd B(n);
//	//for (int i = 0; i < n; ++i) {
//	//	A(i, 0) = x[i] * x[i];
//	//	A(i, 1) = x[i];
//	//	A(i, 2) = 1.0;
//	//	B(i) = y[i];
//	//}
//	//Eigen::VectorXd result = A.colPivHouseholderQr().solve(B);
//	//// 计算极值点坐标
//	//vertexX = -result(1) / (2 * result(0));
//	//return;
//
//
//	////【实现3】
//	double x1 = x[0], x2 = x[1], x3 = x[2];
//	double y1 = y[0], y2 = y[1], y3 = y[2];
//	double denom = (x1 - x2)*(x1 - x3)*(x2 - x3);
//	double a = (x3 * (y2 - y1) + x2 * (y1 - y3) + x1 * (y3 - y2)) / denom;
//	double b = (x3 *x3 * (y1 - y2) + x2 * x2 * (y3 - y1) + x1 * x1 * (y2 - y3)) / denom;
//	vertexX = -b / (2 * a);
//	return;
//
//}



//void fitQuadraticCurve(double x[3], double y[3], double& vertexX) {
//	double sumX = 0.0, sumX2 = 0.0, sumX3 = 0.0, sumX4 = 0.0;
//	double sumY = 0.0, sumXY = 0.0, sumX2Y = 0.0;
//
//	for (int i = 0; i < 3; ++i) {
//		double xi = x[i];
//		double xi2 = xi * xi;
//		double xi3 = xi * xi * xi;
//		double xi4 = xi * xi * xi * xi;
//
//		sumX += xi;
//		sumX2 += xi2;
//		sumX3 += xi3;
//		sumX4 += xi4;
//
//		sumY += y[i];
//		sumXY += xi * y[i];
//		sumX2Y += xi2 * y[i];
//	}
//
//	// 通过解析法计算二次多项式系数
//	double detA = 3 * sumX2 * sumX2 - sumX * sumX2 * 2 + sumX * sumX * sumX2;
//	double a = (sumY * (sumX2 * sumX2 - sumX * sumX2) + sumXY * (sumX * sumX - sumX2 * 3) + sumX2Y * (sumX * 3 - sumX2 * 2))
//		/ detA;
//	double b = (sumY * (sumX * sumX2 - sumX2 * 3) + sumXY * (3 * sumX2 - sumX * 2) + sumX2Y * (sumX * 2 - sumX2))
//		/ detA;
//	double c = (sumY * (sumX2 * sumX - sumX * 2) + sumXY * (sumX - sumX2) + sumX2Y * sumX3)
//		/ detA;
//	//
//	vertexX = -b / (2 * a);
//	return;
//}


__m128 abs_m128(__m128 x) {
	__m128 signBitsMask = _mm_set1_ps(-0.0f);

	// 将输入寄存器的每个元素的符号位取反，并与原始寄存器进行按位与操作
	x = _mm_andnot_ps(signBitsMask, x);

	return x;
}




__m256 abs_m256(__m256 x) {
	__m256 signBitsMask = _mm256_set1_ps(-0.0f);

	// 将输入寄存器的每个元素的符号位取反，并与原始寄存器进行按位与操作
	x = _mm256_andnot_ps(signBitsMask, x);

	return x;
}





void CCalipers_Ins::GetEdgeFromCaliper(cv::Mat& ImageInput, Translationcaliper traslation, Selection selection, double dAngle)
{
	double start, time1, time2, time3, time4;
	start = static_cast<double>(cv::getTickCount());


	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	cv::RotatedRect rMaskRegion(CaliperResult.center, cv::Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
	//
	newStartIndex = 2;
	newEndIndex = m_dMeasureLength1 - 2;
	//【1】开始计算仿射变换后的卡尺数据
	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
	//
	cv::Mat MInvert = cv::getAffineTransform(dst, src);
	double m00 = MInvert.at<double>(0, 0);
	double m01 = MInvert.at<double>(0, 1);
	double m10 = MInvert.at<double>(1, 0);
	double m11 = MInvert.at<double>(1, 1);
	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
	//
	double m02_ori = MInvert.at<double>(0, 2);
	double m12_ori = MInvert.at<double>(1, 2);
	//
	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度


	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
	//
	float p1s[8];
	float p2s[8];
	float p3s[8];
	float p4s[8];
	//float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
	//float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
	//

	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//
	__m256 m00s = _mm256_set1_ps(m00);
	__m256 m10s = _mm256_set1_ps(m10);
	__m256 m01s = _mm256_set1_ps(m01);
	__m256 m11s = _mm256_set1_ps(m11);
	__m256 m02s = _mm256_set1_ps(m02_ori);
	__m256 m12s = _mm256_set1_ps(m12_ori);
	//
	if (ImageInput.type() == CV_8U) {
		//
		uchar* ImageInputdata = ImageInput.data;
		int ImageInputstep = ImageInput.step;
		//
		float m01r = m02 - m01;
		float m11r = m12 - m11;
		//
		for (int r = 0; r < int_MeasureLength2; r++) {
			//
			m01r += m01;
			m11r += m11;
			//
			float x_ori = m01r - m00;
			float y_ori = m11r - m10;
			//
			__m256 x_oris_r = _mm256_add_ps(_mm256_mul_ps(m01s, _mm256_set1_ps(r + 0.5)), m02s);
			__m256 y_oris_r = _mm256_add_ps(_mm256_mul_ps(m11s, _mm256_set1_ps(r + 0.5)), m12s);

			//
			double x_ori_r = m01 * (r + 0.5) + m02_ori;
			double y_ori_r = m11 * (r + 0.5) + m12_ori;
			//
			int c = 0;
			for (; c < int_MeasureLength1 - 7; c += 8) {
				__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5, c + 3.5, c + 2.5, c + 1.5, c + 0.5);
				//将目标点map回原图
				__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
				__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
				//双线性插值
	/*			__m256 x_lows = _mm256_round_ps(x_oris, _MM_FROUND_TO_NEAREST_INT);
				__m256 y_lows = _mm256_round_ps(y_oris,_MM_FROUND_TO_NEAREST_INT);*/

				__m256 x_ori_floors = _mm256_floor_ps(x_oris);
				__m256 y_ori_floors = _mm256_floor_ps(y_oris);
				__m256 xtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(x_oris, x_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
				__m256 x_lows = _mm256_add_ps(x_ori_floors, xtemp);
				__m256 ytemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(y_oris, y_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
				__m256 y_lows = _mm256_add_ps(y_ori_floors, ytemp);
				//

				__m256 as_temp = _mm256_sub_ps(_mm256_sub_ps(y_oris, y_lows), halfones_256);
				__m256 a = abs_m256(as_temp);
				__m256 bs_temp = _mm256_add_ps(_mm256_sub_ps(x_lows, x_oris), onehalfones_256);
				__m256 b = abs_m256(bs_temp);
				//
				//如果越界，设为0
				float x_lows_[8], y_lows_[8];
				_mm256_storeu_ps(x_lows_, x_lows);
				_mm256_storeu_ps(y_lows_, y_lows);
				//

				//float bsc_[8], asc_[8];
				//_mm256_storeu_ps(asc_, a);
				//_mm256_storeu_ps(bsc_, b);


				for (int i = 0; i < 8; i++) {
					int x_low = x_lows_[i];
					int y_low = y_lows_[i];
					//
					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
						p1s[i] = 0;
						p2s[i] = 0;
						p3s[i] = 0;
						p4s[i] = 0;
						continue;
					}
					else {
						flag_warpAffine_mask[c + i] += 1;
					}
					//
					p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
					p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
					p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
					p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];

					//float b_1 = 1 - bsc_[i];
					//float grayvalReal = (1 - asc_[i]) * (p1s[i] * bsc_[i] + p2s[i] * b_1) + asc_[i] * (p3s[i] * b_1 + p4s[i] * bsc_[i]);
					//CaliperGrayval2[c + i] += grayvalReal;

				}
				//
				__m256 p1 = _mm256_load_ps(p1s);
				__m256 p2 = _mm256_load_ps(p2s);
				__m256 p3 = _mm256_load_ps(p3s);
				__m256 p4 = _mm256_load_ps(p4s);
				//
				__m256 a_1 = _mm256_sub_ps(all1_256, a);
				__m256 b_1 = _mm256_sub_ps(all1_256, b);
				//
				__m256 CaliperGrayval2_data = _mm256_load_ps(CaliperGrayval2 + c);
				__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
				__m256 temp2 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a);
				_mm256_store_ps(CaliperGrayval2 + c, _mm256_add_ps(_mm256_add_ps(temp1, temp2), CaliperGrayval2_data));
			}

			x_ori += (m00 * c);
			y_ori += (m10 * c);

			for (; c < int_MeasureLength1; c++) {
				//将目标点map回原图
				x_ori += m00;
				y_ori += m10;
				//【1】双线性插值
				int x_ori_floor = floor(x_ori);
				int y_ori_floor = floor(y_ori);
				int x_low = (x_ori - x_ori_floor > 0.4449) ? x_ori_floor : x_ori_floor - 1;
				int y_low = (y_ori - y_ori_floor > 0.4449) ? y_ori_floor : y_ori_floor - 1;
				float asc = abs(y_ori - y_low - 0.5);
				float bsc = abs(x_low - x_ori + 1.5);
				//
				if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
					continue;
				}
				else {
					flag_warpAffine_mask[c] += 1;
				}
				//
				float p1sc = ImageInputdata[y_low*ImageInputstep + x_low];
				float p2sc = ImageInputdata[y_low*ImageInputstep + x_low + 1];
				float p3sc = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
				float p4sc = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
				//
				float b_1 = 1 - bsc;
				//float b_1 = b_1s[c];
				float grayvalReal = (1 - asc) * (p1sc * bsc + p2sc * b_1) + asc * (p3sc * b_1 + p4sc * bsc);
				CaliperGrayval2[c] += grayvalReal;


			}
		}
	}


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());





	//ProjectionFilteredValues.resize(int_MeasureLength1);
	//for (int i = 0; i < int_MeasureLength1; i++) {
	//	int tempfloor = floor(CaliperGrayval2[i]);
	//	if (CaliperGrayval2[i] - tempfloor > 0.4449) {
	//		ProjectionFilteredValues[i] = tempfloor + 1;
	//	}
	//	else {
	//		ProjectionFilteredValues[i] = tempfloor;
	//	}
	//}








	for (int c = 0; c < int_MeasureLength1; c++) {
		if (flag_warpAffine_mask[c] == 0) {
			CaliperGrayval2[c] = -1;
		}
		else {
			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
		}
	}




	//【2】
	newStartIndex = -1;
	newEndIndex = -1;
	for (int i = 0; i < int_MeasureLength1; i++) {
		if (flag_warpAffine_mask[i] > 0) {
			newStartIndex = i;
			break;
		}
	}
	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
		if (flag_warpAffine_mask[i] > 0) {
			newEndIndex = i;
			break;
		}
	}
	//
	if (newStartIndex <= int_MeasureLength1) {
		for (int i = 0; i < newStartIndex; i++) {
			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
		}
	}
	if (newEndIndex >= 0) {
		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
		}
	}




	//【5】计算差分数据，记录投影数据和差分数据
	//[1]计算差分数据
	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
	//
	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
	if (ksizetemp > int_MeasureLength1) {
		if (int_MeasureLength1>3) {
			filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
		}
		else {
			for (int ab = 0; ab < int_MeasureLength1-1; ab++) {
				CaliperGrayval[ab] = CaliperGrayval2[ab+1]- CaliperGrayval2[ab];
			}
		}
	}
	else if (int_MeasureLength1 > ksizetemp) {
		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
	}
	else {
		for (int ab = 0; ab < int_MeasureLength1 - 1; ab++) {
			CaliperGrayval[ab] = CaliperGrayval2[ab + 1] - CaliperGrayval2[ab];
		}
	}
	//[2]记录投影数据和差分数据
	ProjectionFilteredValues.resize(int_MeasureLength1);
	GradientValues.resize(int_MeasureLength1);
	for (int i = 0; i < int_MeasureLength1; i++) {
		int tempfloor = floor(CaliperGrayval2[i]);
		if (CaliperGrayval2[i] - tempfloor > 0.4449) {
			ProjectionFilteredValues[i] = tempfloor + 1;
		}
		else {
			ProjectionFilteredValues[i] = tempfloor;
		}

		//ProjectionFilteredValues[i] = round(CaliperGrayval2[i]);
		GradientValues[i] = CaliperGrayval[i];
	}





	////调试代码：数据可视化
	//Mat projection(1, int_MeasureLength1,CV_8UC1);
	//Mat gradient(1, int_MeasureLength1, CV_32FC1);
	//for (int i = 0; i < int_MeasureLength1;i++) {
	//	projection.at<uchar>(0, i) = ProjectionFilteredValues[i];
	//	gradient.at<float>(0, i) = GradientValues[i];
	//}




	//【6】根据阈值和极性条件计算取点结果
	m_vEdgesResult.clear();
	int index_start = max(m_dSigma / 2 + 1, newStartIndex);
	int index_end = min(int_MeasureLength1 - (m_dSigma / 2 + 1), newEndIndex);
	//
	double m_pdStart_x = m_pdStart.x;
	double m_pdStart_y = m_pdStart.y;
	double sinangle = sin(dAngle);
	double cosangle = cos(dAngle);
	double dEdgex = 0, dEdgey = 0;
	//
	double angle111 = insmathobject.normalizeAngle(dAngle);
	bool tempflag = (abs(angle111 - halfPI) < 0.0001 || abs(angle111 + halfPI) < 0.0001);
	//
	if (traslation == Translationcaliper::Positive) {
		for (int i = index_start; i < index_end; i++)
		{
			if (CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] > CaliperGrayval[i - 1] && CaliperGrayval[i] > CaliperGrayval[i + 1]))
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Posi.push_back(CaliperGrayval[i]);

			}
		}
	}
	else if (traslation == Translationcaliper::Negative) {
		for (int i = index_start; i < index_end; i++)
		{
			if (-CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] < CaliperGrayval[i - 1] && CaliperGrayval[i] < CaliperGrayval[i + 1]))
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
			}
		}
	}
	else {
		for (int i = index_start; i < index_end; i++)
		{
			if (abs(CaliperGrayval[i]) >= m_nThreshold &&
				(abs(CaliperGrayval[i]) > abs(CaliperGrayval[i - 1]) && abs(CaliperGrayval[i]) > abs(CaliperGrayval[i + 1]))
				)
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
			}
		}
	}


	//
	//std::free(p1s);
	//std::free(p2s);
	//std::free(p3s);
	//std::free(p4s);
	//std::free(as);
	//std::free(bs);
	std::free(CaliperGrayval);
	std::free(CaliperGrayval2);
	std::free(flag_warpAffine_mask);

	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	return;

}










//AVX:稳定版本

//void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
//{
//	double start, time1, time2, time3, time4;
//	start = static_cast<double>(getTickCount());
//
//
//	int height = ImageInput.rows;
//	int width = ImageInput.cols;
//	//
//	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
//	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
//	//
//	newStartIndex = 2;
//	newEndIndex = m_dMeasureLength1 - 2;
//	//【1】开始计算仿射变换后的卡尺数据
//	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
//	//
//	Mat MInvert = cv::getAffineTransform(dst, src);
//	double m00 = MInvert.at<double>(0, 0);
//	double m01 = MInvert.at<double>(0, 1);
//	double m10 = MInvert.at<double>(1, 0);
//	double m11 = MInvert.at<double>(1, 1);
//	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
//	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
//	//
//	double m02_ori = MInvert.at<double>(0, 2);
//	double m12_ori = MInvert.at<double>(1, 2);
//	//
//	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
//	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度
//
//
//	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
//	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	float p1s[8];
//	float p2s[8];
//	float p3s[8];
//	float p4s[8];
//	//float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//	//
//	__m256 m00s = _mm256_set1_ps(m00);
//	__m256 m10s = _mm256_set1_ps(m10);
//	__m256 m01s = _mm256_set1_ps(m01);
//	__m256 m11s = _mm256_set1_ps(m11);
//	__m256 m02s = _mm256_set1_ps(m02_ori);
//	__m256 m12s = _mm256_set1_ps(m12_ori);
//	//
//	if (ImageInput.type() == CV_8U) {
//		//
//		uchar* ImageInputdata = ImageInput.data;
//		int ImageInputstep = ImageInput.step;
//		//
//		float m01r = m02 - m01;
//		float m11r = m12 - m11;
//		//
//		for (int r = 0; r < int_MeasureLength2; r++) {
//			//
//			m01r += m01;
//			m11r += m11;
//			//
//			float x_ori = m01r - m00;
//			float y_ori = m11r - m10;
//			//
//			__m256 x_oris_r = _mm256_add_ps(_mm256_mul_ps(m01s, _mm256_set1_ps(r + 0.5)), m02s);
//			__m256 y_oris_r = _mm256_add_ps(_mm256_mul_ps(m11s, _mm256_set1_ps(r + 0.5)), m12s);
//
//			//
//			double x_ori_r = m01 * (r + 0.5) + m02_ori;
//			double y_ori_r = m11 * (r + 0.5) + m12_ori;
//			//
//			int c = 0;
//			for (; c < int_MeasureLength1 - 7; c += 8) {
//				__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5,c + 3.5, c + 2.5, c + 1.5, c + 0.5);
//				//将目标点map回原图
//				__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
//				__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
//				//双线性插值
//	/*			__m256 x_lows = _mm256_round_ps(x_oris, _MM_FROUND_TO_NEAREST_INT);
//				__m256 y_lows = _mm256_round_ps(y_oris,_MM_FROUND_TO_NEAREST_INT);*/
//
//				__m256 x_ori_floors = _mm256_floor_ps(x_oris);
//				__m256 y_ori_floors = _mm256_floor_ps(y_oris);
//				__m256 xtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(x_oris, x_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
//				__m256 x_lows = _mm256_add_ps(x_ori_floors, xtemp);
//				__m256 ytemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(y_oris, y_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
//				__m256 y_lows = _mm256_add_ps(y_ori_floors, ytemp);
//				//
//				
//				__m256 as_temp = _mm256_sub_ps(_mm256_sub_ps(y_oris, y_lows), halfones_256);
//				__m256 a = abs_m256(as_temp);
//				__m256 bs_temp = _mm256_add_ps(_mm256_sub_ps(x_lows, x_oris), onehalfones_256);
//				__m256 b = abs_m256(bs_temp);
//				//
//				//如果越界，设为0
//				float x_lows_[8], y_lows_[8];
//				_mm256_storeu_ps(x_lows_, x_lows);
//				_mm256_storeu_ps(y_lows_, y_lows);
//				//
//
//				float bsc_[8], asc_[8];
//				_mm256_storeu_ps(asc_, a);
//				_mm256_storeu_ps(bsc_, b);
//
//
//				for (int i = 0; i < 8; i++) {
//					int x_low = x_lows_[i];
//					int y_low = y_lows_[i];
//					//
//					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//						continue;
//					}
//					else {
//						flag_warpAffine_mask[c + i] += 1;
//					}
//					//
//					p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
//					p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//					p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//					p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//
//					float b_1 = 1 - bsc_[i];
//					float grayvalReal = (1 - asc_[i]) * (p1s[i] * bsc_[i] + p2s[i] * b_1) + asc_[i] * (p3s[i] * b_1 + p4s[i] * bsc_[i]);
//					CaliperGrayval2[c + i] += grayvalReal;
//
//				}
//				////
//				//__m256 p1 = _mm256_load_ps(p1s);
//				//__m256 p2 = _mm256_load_ps(p2s);
//				//__m256 p3 = _mm256_load_ps(p3s);
//				//__m256 p4 = _mm256_load_ps(p4s);
//				////
//				//__m256 a_1 = _mm256_sub_ps(all1_256, a);
//				//__m256 b_1 = _mm256_sub_ps(all1_256, b);
//				////
//				//__m256 CaliperGrayval2_data = _mm256_load_ps(CaliperGrayval2 + c);
//				//__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
//				//__m256 temp2 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a);
//				//_mm256_store_ps(CaliperGrayval2 + c, _mm256_add_ps(_mm256_add_ps(temp1, temp2), CaliperGrayval2_data));
//			}
//
//			x_ori += (m00 * c);
//			y_ori += (m10 * c);
//
//			for (; c < int_MeasureLength1; c++) {
//				//将目标点map回原图
//				x_ori += m00;
//				y_ori += m10;
//				//【1】双线性插值
//				int x_ori_floor = floor(x_ori);
//				int y_ori_floor = floor(y_ori);
//				int x_low = (x_ori - x_ori_floor > 0.4449) ? x_ori_floor : x_ori_floor - 1;
//				int y_low = (y_ori - y_ori_floor > 0.4449) ? y_ori_floor : y_ori_floor - 1;
//				float asc = abs(y_ori - y_low - 0.5);
//				float bsc = abs(x_low - x_ori + 1.5);
//				//
//				if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//					continue;
//				}
//				else {
//					flag_warpAffine_mask[c] += 1;
//				}
//				//
//				float p1sc = ImageInputdata[y_low*ImageInputstep + x_low];
//				float p2sc = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//				float p3sc = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//				float p4sc = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//				//
//				float b_1 = 1 - bsc;
//				//float b_1 = b_1s[c];
//				float grayvalReal = (1 - asc) * (p1sc * bsc + p2sc * b_1) + asc * (p3sc * b_1 + p4sc * bsc);
//				CaliperGrayval2[c] += grayvalReal;
//
//
//			}
//		}
//	}
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//
//
//	//ProjectionFilteredValues.resize(int_MeasureLength1);
//	//for (int i = 0; i < int_MeasureLength1; i++) {
//	//	int tempfloor = floor(CaliperGrayval2[i]);
//	//	if (CaliperGrayval2[i] - tempfloor > 0.4449) {
//	//		ProjectionFilteredValues[i] = tempfloor + 1;
//	//	}
//	//	else {
//	//		ProjectionFilteredValues[i] = tempfloor;
//	//	}
//	//}
//
//
//
//
//
//
//
//	
//	for (int c = 0; c < int_MeasureLength1; c++) {
//		if (flag_warpAffine_mask[c] == 0) {
//			CaliperGrayval2[c] = -1;
//		}
//		else {
//			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
//		}
//	}
//
//
//
//
//	//【2】
//	newStartIndex = -1;
//	newEndIndex = -1;
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newStartIndex = i;
//			break;
//		}
//	}
//	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newEndIndex = i;
//			break;
//		}
//	}
//	//
//	if (newStartIndex <= int_MeasureLength1) {
//		for (int i = 0; i < newStartIndex; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
//		}
//	}
//	if (newEndIndex >= 0) {
//		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
//		}
//	}
//
//
//
//
//
//
//
//	//【5】计算差分数据，记录投影数据和差分数据
//	//[1]计算差分数据
//	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
//	if (ksizetemp > int_MeasureLength1) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
//	}
//	else if (int_MeasureLength1 > 3) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
//	}
//	else {
//		CaliperGrayval = CaliperGrayval2;
//	}
//	//[2]记录投影数据和差分数据
//	ProjectionFilteredValues.resize(int_MeasureLength1);
//	GradientValues.resize(int_MeasureLength1);
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		int tempfloor = floor(CaliperGrayval2[i]);
//		if (CaliperGrayval2[i] - tempfloor > 0.4449) {
//			ProjectionFilteredValues[i] = tempfloor + 1;
//		}
//		else {
//			ProjectionFilteredValues[i] = tempfloor;
//		}
//
//		//ProjectionFilteredValues[i] = round(CaliperGrayval2[i]);
//		GradientValues[i] = CaliperGrayval[i];
//	}
//
//
//
//
//
//	////调试代码：数据可视化
//	//Mat projection(1, int_MeasureLength1,CV_8UC1);
//	//Mat gradient(1, int_MeasureLength1, CV_32FC1);
//	//for (int i = 0; i < int_MeasureLength1;i++) {
//	//	projection.at<uchar>(0, i) = ProjectionFilteredValues[i];
//	//	gradient.at<float>(0, i) = GradientValues[i];
//	//}
//
//
//
//
//	//【6】根据阈值和极性条件计算取点结果
//	m_vEdgesResult.clear();
//	int index_start = max(m_dSigma / 2 + 1, newStartIndex);
//	int index_end = min(int_MeasureLength1 - (m_dSigma / 2 + 1), newEndIndex);
//	//
//	double m_pdStart_x = m_pdStart.x;
//	double m_pdStart_y = m_pdStart.y;
//	double sinangle = sin(dAngle);
//	double cosangle = cos(dAngle);
//	double dEdgex = 0, dEdgey = 0;
//	//
//	bool tempflag = (abs(dAngle - halfPI) < 0.0001 || abs(dAngle - onehalfPI) < 0.0001);
//	//
//	if (traslation == Translation::Positive) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] > CaliperGrayval[i - 1] && CaliperGrayval[i] > CaliperGrayval[i + 1]))
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//
//			}
//		}
//	}
//	else if (traslation == Translation::Negative) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (-CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] < CaliperGrayval[i - 1] && CaliperGrayval[i] < CaliperGrayval[i + 1]))
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//	else {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (abs(CaliperGrayval[i]) >= m_nThreshold &&
//				(abs(CaliperGrayval[i]) > abs(CaliperGrayval[i - 1]) && abs(CaliperGrayval[i]) > abs(CaliperGrayval[i + 1]))
//				)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//
//
//	//
//	//std::free(p1s);
//	//std::free(p2s);
//	//std::free(p3s);
//	//std::free(p4s);
//	//std::free(as);
//	//std::free(bs);
//	std::free(CaliperGrayval);
//	std::free(CaliperGrayval2);
//	std::free(flag_warpAffine_mask);
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return;
//
//}










//SSE:稳定版本

//void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
//{
//	double start, time1, time2, time3, time4;
//	start = static_cast<double>(getTickCount());
//
//
//	int height = ImageInput.rows;
//	int width = ImageInput.cols;
//	//
//	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
//	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
//	//
//	newStartIndex = 2;
//	newEndIndex = m_dMeasureLength1 - 2;
//	//【1】开始计算仿射变换后的卡尺数据
//	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
//	//
//	Mat MInvert = cv::getAffineTransform(dst, src);
//	double m00 = MInvert.at<double>(0, 0);
//	double m01 = MInvert.at<double>(0, 1);
//	double m10 = MInvert.at<double>(1, 0);
//	double m11 = MInvert.at<double>(1, 1);
//	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
//	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
//	//
//	double m02_ori = MInvert.at<double>(0, 2);
//	double m12_ori = MInvert.at<double>(1, 2);
//	//
//	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
//	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度
//
//
//	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
//	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	float p1s[4];
//	float p2s[4];
//	float p3s[4];
//	float p4s[4];
//	//float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//	//
//	__m128 m00s = _mm_set1_ps(m00);
//	__m128 m10s = _mm_set1_ps(m10);
//	__m128 m01s = _mm_set1_ps(m01);
//	__m128 m11s = _mm_set1_ps(m11);
//	__m128 m02s = _mm_set1_ps(m02_ori);
//	__m128 m12s = _mm_set1_ps(m12_ori);
//	//
//	if (ImageInput.type() == CV_8U) {
//		//
//		uchar* ImageInputdata = ImageInput.data;
//		int ImageInputstep = ImageInput.step;
//		//
//		float m01r = m02 - m01;
//		float m11r = m12 - m11;
//		//
//		for (int r = 0; r < int_MeasureLength2; r++) {
//			//
//			m01r += m01;
//			m11r += m11;
//			//
//			float x_ori = m01r - m00;
//			float y_ori = m11r - m10;
//			//
//			__m128 x_oris_r = _mm_add_ps(_mm_mul_ps(m01s, _mm_set1_ps(r + 0.5)), m02s);
//			__m128 y_oris_r = _mm_add_ps(_mm_mul_ps(m11s, _mm_set1_ps(r + 0.5)), m12s);
//			//
//			double x_ori_r = m01 * (r + 0.5) + m02_ori;
//			double y_ori_r = m11 * (r + 0.5) + m12_ori;
//			//
//			int c = 0;
//			for (; c < int_MeasureLength1 - 3; c += 4) {
//				__m128 inputxs = _mm_set_ps(c + 3.5, c + 2.5, c + 1.5, c + 0.5);
//				//将目标点map回原图
//				__m128 x_oris = _mm_add_ps(_mm_mul_ps(inputxs, m00s), x_oris_r);
//				__m128 y_oris = _mm_add_ps(_mm_mul_ps(inputxs, m10s), y_oris_r);
//				//双线性插值
//				__m128 x_ori_floors = _mm_floor_ps(x_oris);
//				__m128 y_ori_floors = _mm_floor_ps(y_oris);
//				__m128 xtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(x_oris, x_ori_floors), halfones), highBitsMask), fuones);
//				__m128 x_lows = _mm_add_ps(x_ori_floors, xtemp);
//				__m128 ytemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(y_oris, y_ori_floors), halfones), highBitsMask), fuones);
//				__m128 y_lows = _mm_add_ps(y_ori_floors, ytemp);
//				
//				__m128 as_temp = _mm_sub_ps(_mm_sub_ps(y_oris, y_lows), halfones);
//				__m128 a = abs_m128(as_temp);
//				__m128 bs_temp = _mm_add_ps(_mm_sub_ps(x_lows, x_oris), onehalfones);
//				__m128 b = abs_m128(bs_temp);
//				//
//				//如果越界，设为0
//				float x_lows_[4], y_lows_[4];
//				_mm_storeu_ps(x_lows_, x_lows);
//				_mm_storeu_ps(y_lows_, y_lows);
//				for (int i = 0; i < 4; i++) {
//					int x_low = x_lows_[i];
//					int y_low = y_lows_[i];
//					//
//					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//p1s[i] = 0;
//p2s[i] = 0;
//p3s[i] = 0;
//p4s[i] = 0;
//						continue;
//					}
//					else {
//						flag_warpAffine_mask[c + i] += 1;
//					}
//					//
//					p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
//					p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//					p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//					p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//				}
//				//
//				__m128 p1 = _mm_load_ps(p1s);
//				__m128 p2 = _mm_load_ps(p2s);
//				__m128 p3 = _mm_load_ps(p3s);
//				__m128 p4 = _mm_load_ps(p4s);
//				//
//				__m128 a_1 = _mm_sub_ps(all1, a);
//				__m128 b_1 = _mm_sub_ps(all1, b);
//				//
//				__m128 CaliperGrayval2_data = _mm_load_ps(CaliperGrayval2 + c);
//				__m128 temp1 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p1, b), _mm_mul_ps(p2, b_1)), a_1);
//				__m128 temp2 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p4, b), _mm_mul_ps(p3, b_1)), a);
//				_mm_store_ps(CaliperGrayval2 + c, _mm_add_ps(_mm_add_ps(temp1, temp2), CaliperGrayval2_data));
//			}
//
//			x_ori += (m00 * c);
//			y_ori += (m10 * c);
//
//			for (; c < int_MeasureLength1; c++) {
//				//将目标点map回原图
//				x_ori += m00;
//				y_ori += m10;
//				//【1】双线性插值
//				int x_ori_floor = floor(x_ori);
//				int y_ori_floor = floor(y_ori);
//				int x_low = (x_ori - x_ori_floor > 0.4449) ? x_ori_floor : x_ori_floor - 1;
//				int y_low = (y_ori - y_ori_floor > 0.4449) ? y_ori_floor : y_ori_floor - 1;
//				float asc = abs(y_ori - y_low - 0.5);
//				float bsc = abs(x_low - x_ori + 1.5);
//				//
//				if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//					continue;
//				}
//				else {
//					flag_warpAffine_mask[c] += 1;
//				}
//				//
//				float p1sc = ImageInputdata[y_low*ImageInputstep + x_low];
//				float p2sc = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//				float p3sc = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//				float p4sc = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//				//
//				float b_1 = 1 - bsc;
//				//float b_1 = b_1s[c];
//				float grayvalReal = (1 - asc) * (p1sc * bsc + p2sc * b_1) + asc * (p3sc * b_1 + p4sc * bsc);
//				CaliperGrayval2[c] += grayvalReal;
//
//
//			}
//		}
//	}
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//
//	//
//	for (int c = 0; c < int_MeasureLength1; c++) {
//		if (flag_warpAffine_mask[c] == 0) {
//			CaliperGrayval2[c] = -1;
//		}
//		else {
//			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
//		}
//	}
//
//
//
//
//	//【2】
//	newStartIndex = -1;
//	newEndIndex = -1;
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newStartIndex = i;
//			break;
//		}
//	}
//	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newEndIndex = i;
//			break;
//		}
//	}
//	//
//	if (newStartIndex <= int_MeasureLength1) {
//		for (int i = 0; i < newStartIndex; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
//		}
//	}
//	if (newEndIndex >= 0) {
//		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
//		}
//	}
//
//
//
//
//
//
//
//	//【5】计算差分数据，记录投影数据和差分数据
//	//[1]计算差分数据
//	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
//	if (ksizetemp > int_MeasureLength1) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
//	}
//	else if (int_MeasureLength1 > 3) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
//	}
//	else {
//		CaliperGrayval = CaliperGrayval2;
//	}
//	//[2]记录投影数据和差分数据
//	ProjectionFilteredValues.resize(int_MeasureLength1);
//	GradientValues.resize(int_MeasureLength1);
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		int tempfloor = floor(CaliperGrayval2[i]);
//		if (CaliperGrayval2[i] - tempfloor > 0.4449) {
//			ProjectionFilteredValues[i] = tempfloor + 1;
//		}
//		else {
//			ProjectionFilteredValues[i] = tempfloor;
//		}
//
//		//ProjectionFilteredValues[i] = round(CaliperGrayval2[i]);
//		GradientValues[i] = CaliperGrayval[i];
//	}
//
//
//
//
//
//
//	//【6】根据阈值和极性条件计算取点结果
//	m_vEdgesResult.clear();
//	int index_start = max(m_dSigma / 2 + 1, newStartIndex);
//	int index_end = min(int_MeasureLength1 - (m_dSigma / 2 + 1), newEndIndex);
//	//
//	double m_pdStart_x = m_pdStart.x;
//	double m_pdStart_y = m_pdStart.y;
//	double sinangle = sin(dAngle);
//	double cosangle = cos(dAngle);
//	double dEdgex = 0, dEdgey = 0;
//	//
//	bool tempflag = (abs(dAngle - halfPI) < 0.0001 || abs(dAngle - onehalfPI) < 0.0001);
//	//
//	if (traslation == Translation::Positive) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i]> CaliperGrayval[i-1] && CaliperGrayval[i] > CaliperGrayval[i + 1]))
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//
//			}
//		}
//	}
//	else if (traslation == Translation::Negative) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (-CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] < CaliperGrayval[i - 1] && CaliperGrayval[i] < CaliperGrayval[i + 1]))
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//	else {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (abs(CaliperGrayval[i]) >= m_nThreshold && 
//				(abs(CaliperGrayval[i]) > abs(CaliperGrayval[i - 1]) && abs(CaliperGrayval[i]) >abs( CaliperGrayval[i + 1]))
//				)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (tempflag) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//
//
//	//
//	//std::free(p1s);
//	//std::free(p2s);
//	//std::free(p3s);
//	//std::free(p4s);
//	//std::free(as);
//	//std::free(bs);
//	std::free(CaliperGrayval);
//	std::free(CaliperGrayval2);
//	std::free(flag_warpAffine_mask);
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return;
//
//}




////2023.12.19sse加速对照备份

//void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
//{
//	double start, time1, time2, time3, time4;
//	start = static_cast<double>(getTickCount());
//
//
//	int height = ImageInput.rows;
//	int width = ImageInput.cols;
//	//
//	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
//	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
//	//
//	newStartIndex = 2;
//	newEndIndex = m_dMeasureLength1 - 2;
//	//【1】开始计算仿射变换后的卡尺数据
//	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
//	//
//	Mat MInvert = cv::getAffineTransform(dst, src);
//	double m00 = MInvert.at<double>(0, 0);
//	double m01 = MInvert.at<double>(0, 1);
//	double m10 = MInvert.at<double>(1, 0);
//	double m11 = MInvert.at<double>(1, 1);
//	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
//	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
//	//
//	double m02_ori = MInvert.at<double>(0, 2);
//	double m12_ori = MInvert.at<double>(1, 2);
//	//
//	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
//	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度
//
//
//	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
//	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	float *p1s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p2s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p3s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p4s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//	//
//	__m128 m00s = _mm_set1_ps(m00);
//	__m128 m10s = _mm_set1_ps(m10);
//	__m128 m01s = _mm_set1_ps(m01);
//	__m128 m11s = _mm_set1_ps(m11);
//	__m128 m02s = _mm_set1_ps(m02_ori);
//	__m128 m12s = _mm_set1_ps(m12_ori);
//	//
//	if (ImageInput.type() == CV_8U) {
//		//
//		uchar* ImageInputdata = ImageInput.data;
//		int ImageInputstep = ImageInput.step;
//		//
//		float m01r = m02 - m01;
//		float m11r = m12 - m11;
//		//
//		for (int r = 0; r < int_MeasureLength2; r++) {
//			//
//			m01r += m01;
//			m11r += m11;
//			//
//			float x_ori = m01r - m00;
//			float y_ori = m11r - m10;
//			//
//			__m128 x_oris_r = _mm_add_ps(_mm_mul_ps(m01s, _mm_set1_ps(r + 0.5)), m02s);
//			__m128 y_oris_r = _mm_add_ps(_mm_mul_ps(m11s, _mm_set1_ps(r + 0.5)), m12s);
//			//
//			double x_ori_r = m01 * (r + 0.5) + m02_ori;
//			double y_ori_r = m11 * (r + 0.5) + m12_ori;
//			//
//			int c;
//			for (c = 0; c < int_MeasureLength1-3; c+=4) {
//				__m128 inputxs = _mm_set_ps(c + 3.5, c + 2.5, c + 1.5, c + 0.5);
//
//				//将目标点map回原图
//				double inputx0 = c + 0.5;
//				double x_ori0 = m00 * inputx0 + x_ori_r;
//				double y_ori0 = m10 * inputx0 + y_ori_r;
//				double inputx1 = c + 1.5;
//				double x_ori1 = m00 * inputx1 + x_ori_r;
//				double y_ori1 = m10 * inputx1 + y_ori_r;
//				double inputx2 = c +2.5;
//				double x_ori2 = m00 * inputx2 + x_ori_r;
//				double y_ori2 = m10 * inputx2 + y_ori_r;
//				double inputx3 = c + 3.5;
//				double x_ori3 = m00 * inputx3 + x_ori_r;
//				double y_ori3 = m10 * inputx3 + y_ori_r;
//
//				__m128 x_oris = _mm_add_ps(_mm_mul_ps(inputxs,m00s), x_oris_r);
//				__m128 y_oris = _mm_add_ps(_mm_mul_ps(inputxs,m10s), y_oris_r);
//
//
//
//				//【1】双线性插值
//				int x_ori_floor0 = floor(x_ori0);
//				int y_ori_floor0 = floor(y_ori0);
//				int x_ori_floor1 = floor(x_ori1);
//				int y_ori_floor1 = floor(y_ori1);
//				int x_ori_floor2 = floor(x_ori2);
//				int y_ori_floor2 = floor(y_ori2);
//				int x_ori_floor3 = floor(x_ori3);
//				int y_ori_floor3 = floor(y_ori3);
//
//				__m128 x_ori_floors = _mm_floor_ps(x_oris);
//				__m128 y_ori_floors = _mm_floor_ps(y_oris);
//
//				int x_low0 = (x_ori0 - x_ori_floor0 > 0.5) ? x_ori_floor0 : x_ori_floor0 - 1;
//				int y_low0 = (y_ori0 - y_ori_floor0 > 0.5) ? y_ori_floor0 : y_ori_floor0 - 1;
//				int x_low1 = (x_ori1 - x_ori_floor1 > 0.5) ? x_ori_floor1 : x_ori_floor1 - 1;
//				int y_low1 = (y_ori1 - y_ori_floor1 > 0.5) ? y_ori_floor1 : y_ori_floor1 - 1;
//				int x_low2 = (x_ori2 - x_ori_floor2 > 0.5) ? x_ori_floor2 : x_ori_floor2 - 1;
//				int y_low2 = (y_ori2 - y_ori_floor2 > 0.5) ? y_ori_floor2 : y_ori_floor2 - 1;
//				int x_low3 = (x_ori3 - x_ori_floor3 > 0.5) ? x_ori_floor3 : x_ori_floor3 - 1;
//				int y_low3 = (y_ori3 - y_ori_floor3 > 0.5) ? y_ori_floor3 : y_ori_floor3 - 1;
//
//				__m128 halfones = _mm_set1_ps(0.5);
//				__m128 fuones = _mm_set1_ps(-1.0f);
//				__m128 highBitsMask = _mm_set1_ps(1.0f);
//				__m128 xtemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(x_oris, x_ori_floors), halfones), highBitsMask), fuones);
//				__m128 x_lows = _mm_add_ps(x_ori_floors, xtemp);
//				__m128 ytemp = _mm_mul_ps(_mm_and_ps(_mm_cmple_ps(_mm_sub_ps(y_oris, y_ori_floors), halfones), highBitsMask), fuones);
//				__m128 y_lows = _mm_add_ps(y_ori_floors, ytemp);
//
//				
//				double a0 = abs(y_ori0 - y_low0 - 0.5);
//				double b0 = abs(x_low0 - x_ori0 + 1.5);
//				double a1 = abs(y_ori1 - y_low1 - 0.5);
//				double b1 = abs(x_low1 - x_ori1 + 1.5);
//				double a2 = abs(y_ori2 - y_low2 - 0.5);
//				double b2 = abs(x_low2 - x_ori2 + 1.5);
//				double a3 = abs(y_ori3 - y_low3 - 0.5);
//				double b3 = abs(x_low3 - x_ori3 + 1.5);
//
//
//				__m128 onehalfones = _mm_set1_ps(1.5);
//				__m128 as_temp = _mm_sub_ps(_mm_sub_ps(y_oris, y_lows), halfones);
//				__m128 as_ = abs_m128(as_temp);
//				__m128 bs_temp = _mm_add_ps(_mm_sub_ps(x_lows, x_oris), onehalfones);
//				__m128 bs_ = abs_m128(bs_temp);
//
//				_mm_store_ps(as+c, as_);
//				_mm_store_ps(bs+c, bs_);
//				//
//
//
//				//如果越界，设为0
//				float x_lows_[4], y_lows_[4];
//				_mm_storeu_ps(x_lows_, x_lows);
//				_mm_storeu_ps(y_lows_, y_lows);
//				for (int i = 0; i < 4; i++) {
//					int x_low = x_lows_[i];
//					int y_low = y_lows_[i];
//					//
//					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//						continue;
//					}
//					else {
//						flag_warpAffine_mask[c+i] += 1;
//					}
//
//					//
//					p1s[c + i] = ImageInputdata[y_low*ImageInputstep + x_low];
//					p2s[c + i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//					p3s[c + i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//					p4s[c + i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//					//
//					//uchar* t1 = ImageInputdata + y_low * ImageInputstep + x_low;
//					//p1s[c] = *t1;
//					//p2s[c] = *(t1 + 1);
//					//p3s[c] = *(t1 + ImageInputstep + 1);
//					//p4s[c] = *(t1 + ImageInputstep);
//				}
//			}
//
//
//			for (; c < int_MeasureLength1; c++) {
//				//将目标点map回原图
//				x_ori += m00;
//				y_ori += m10;
//
//				//【1】双线性插值
//				int x_ori_floor = floor(x_ori);
//				int y_ori_floor = floor(y_ori);
//				int x_low = (x_ori - x_ori_floor > 0.5) ? x_ori_floor : x_ori_floor - 1;
//				int y_low = (y_ori - y_ori_floor > 0.5) ? y_ori_floor : y_ori_floor - 1;
//
//
//				as[c] = abs(y_ori - y_low - 0.5);
//				bs[c] = abs(x_low - x_ori + 1.5);
//
//				//
//				if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
//					continue;
//				}
//				else {
//					flag_warpAffine_mask[c] += 1;
//				}
//
//				//
//				p1s[c] = ImageInputdata[y_low*ImageInputstep + x_low];
//				p2s[c] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
//				p3s[c] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
//				p4s[c] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
//				//
//				//uchar* t1 = ImageInputdata + y_low * ImageInputstep + x_low;
//				//p1s[c] = *t1;
//				//p2s[c] = *(t1 + 1);
//				//p3s[c] = *(t1 + ImageInputstep + 1);
//				//p4s[c] = *(t1 + ImageInputstep);
//			}
//
//
//
//			//sse加速
//			for (c = 0; c < int_MeasureLength1 - 3;c+=4) {
//				__m128 p1 = _mm_load_ps(p1s + c);
//				__m128 p2 = _mm_load_ps(p2s + c);
//				__m128 p3 = _mm_load_ps(p3s + c);
//				__m128 p4 = _mm_load_ps(p4s + c);
//				//
//				__m128 a = _mm_load_ps(as + c);
//				__m128 b = _mm_load_ps(bs + c);
//				__m128 a_1 = _mm_sub_ps(all1, a);
//				__m128 b_1 = _mm_sub_ps(all1, b);
//				//__m128 a_1 = _mm_load_ps((const float *)(a_1s + c));
//				//__m128 b_1 = _mm_load_ps((const float *)(b_1s + c));
//				
//				//
//				__m128 CaliperGrayval2_data = _mm_load_ps(CaliperGrayval2 + c);
//				//
//				__m128 temp1 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p1, b), _mm_mul_ps(p2, b_1)),a_1);
//				__m128 temp2 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p4, b), _mm_mul_ps(p3, b_1)), a);
//				_mm_store_ps(CaliperGrayval2 + c,_mm_add_ps(_mm_add_ps(temp1, temp2), CaliperGrayval2_data));
//			}
//			for (; c < int_MeasureLength1; c++) {
//				float b_1 = 1 - bs[c];
//				//float b_1 = b_1s[c];
//				float grayvalReal = (1-as[c]) * (p1s[c] * bs[c] + p2s[c] * b_1) + as[c] * (p3s[c] * b_1 + p4s[c] * bs[c]);
//				CaliperGrayval2[c] += grayvalReal;
//			}
//
//
//			////avx加速
//			//for (c = 0; c < int_MeasureLength1 - 7; c += 8) {
//			//	__m256 p1 = _mm256_load_ps(p1s + c);
//			//	__m256 p2 = _mm256_load_ps(p2s + c);
//			//	__m256 p3 = _mm256_load_ps(p3s + c);
//			//	__m256 p4 = _mm256_load_ps(p4s + c);
//			//	//
//			//	__m256 a = _mm256_load_ps(as + c);
//			//	__m256 b = _mm256_load_ps(bs + c);
//			//	__m256 a_1 = _mm256_sub_ps(all1_256, a);
//			//	__m256 b_1 = _mm256_sub_ps(all1_256, b);
//			//	//
//			//	__m256 CaliperGrayval2_data = _mm256_load_ps(CaliperGrayval2 + c);
//			//	//
//			//	__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
//			//	__m256 temp2 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a);
//			//	_mm256_store_ps(CaliperGrayval2 + c, _mm256_add_ps(_mm256_add_ps(temp1, temp2), CaliperGrayval2_data));
//			//}
//			//for (; c < int_MeasureLength1; c++) {
//			//	float b_1 = 1 - bs[c];
//			//	float grayvalReal = (1 - as[c]) * (p1s[c] * bs[c] + p2s[c] * b_1) + as[c] * (p3s[c] * b_1 + p4s[c] * bs[c]);
//			//	CaliperGrayval2[c] += grayvalReal;
//			//}
//		}
//	}
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//
//	//
//	for (int c = 0; c < int_MeasureLength1; c++) {
//		if (flag_warpAffine_mask[c] == 0) {
//			CaliperGrayval2[c] = -1;
//		}
//		else {
//			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
//		}
//	}
//
//
//
//
//	//【2】
//	newStartIndex = -1;
//	newEndIndex = -1;
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newStartIndex = i;
//			break;
//		}
//	}
//	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newEndIndex = i;
//			break;
//		}
//	}
//	//
//	if (newStartIndex <= int_MeasureLength1) {
//		for (int i = 0; i < newStartIndex; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
//		}
//	}
//	if (newEndIndex >= 0) {
//		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
//		}
//	}
//
//
//
//
//
//
//
//	//【5】计算差分数据，记录投影数据和差分数据
//	//[1]计算差分数据
//	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
//	if (ksizetemp > int_MeasureLength1) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
//	}
//	else if (int_MeasureLength1 > 3) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
//	}
//	else {
//		CaliperGrayval = CaliperGrayval2;
//	}
//	//[2]记录投影数据和差分数据
//	ProjectionFilteredValues.resize(int_MeasureLength1);
//	GradientValues.resize(int_MeasureLength1);
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		ProjectionFilteredValues[i] = round(CaliperGrayval2[i]);
//		GradientValues[i] = CaliperGrayval[i];
//	}
//
//
//
//
//
//
//	//【6】根据阈值和极性条件计算取点结果
//	m_vEdgesResult.clear();
//	int index_start = max(2, newStartIndex);
//	int index_end = min(int_MeasureLength1 - 2, newEndIndex);
//	//
//	double m_pdStart_x = m_pdStart.x;
//	double m_pdStart_y = m_pdStart.y;
//	double sinangle = sin(dAngle);
//	double cosangle = cos(dAngle);
//	double dEdgex = 0, dEdgey = 0;
//	//
//	if (traslation == Translation::Positive) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (CaliperGrayval[i] >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//
//			}
//		}
//	}
//	else if (traslation == Translation::Negative) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (-CaliperGrayval[i] >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//	else {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (abs(CaliperGrayval[i]) >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//
//
//	//
//	std::free(p1s);
//	std::free(p2s);
//	std::free(p3s);
//	std::free(p4s);
//	std::free(as);
//	std::free(bs);
//	std::free(CaliperGrayval);
//	std::free(CaliperGrayval2);
//	std::free(flag_warpAffine_mask);
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return;
//
//}




//12.14加速稳定版本

//void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
//{
//	double start, time1, time2, time3, time4;
//	start = static_cast<double>(getTickCount());
//
//
//	int height = ImageInput.rows;
//	int width = ImageInput.cols;
//	//
//	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
//	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
//	//
//	newStartIndex = 2;
//	newEndIndex = m_dMeasureLength1 - 2;
//	//【1】开始计算仿射变换后的卡尺数据
//	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
//	//
//	Mat MInvert = cv::getAffineTransform(dst, src);
//	double m00 = MInvert.at<double>(0, 0);
//	double m01 = MInvert.at<double>(0, 1);
//	double m10 = MInvert.at<double>(1, 0);
//	double m11 = MInvert.at<double>(1, 1);
//	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
//	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
//	//
//	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
//	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度
//
//
//
//	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
//	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	float *p1s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p2s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p3s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *p4s = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
//	float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//	if (ImageInput.type() == CV_8U) {
//		//
//		uchar* ImageInputdata = ImageInput.data;
//		int ImageInputstep = ImageInput.step;
//		//
//		float m01r = m02 - m01;
//		float m11r = m12 - m11;
//		for (int r = 0; r < int_MeasureLength2; r++) {
//			m01r += m01;
//			m11r += m11;
//			//
//			float x_ori = m01r - m00;
//			float y_ori = m11r - m10;
//			//
//			int c;
//			for (c = 0; c < int_MeasureLength1; c++) {
//				//将目标点map回原图
//				x_ori += m00;
//				y_ori += m10;
//
//				//【1】双线性插值
//				int x_ori_floor = floor(x_ori);
//				int y_ori_floor = floor(y_ori);
//				//
//				int x_low = (x_ori - x_ori_floor > 0.5) ? x_ori_floor : x_ori_floor - 1;
//				int y_low = (y_ori - y_ori_floor > 0.5) ? y_ori_floor : y_ori_floor - 1;
//				//如果越界，设为0
//				if (x_low < 0 || y_low < 0 || x_low >= width-1 || y_low >= height-1) {
//					continue;
//				}
//				else {
//					flag_warpAffine_mask[c] += 1;
//				}
//				//
//				as[c] = abs(y_ori - y_low - 0.5);
//				bs[c] = abs(x_low - x_ori + 1.5);
//				//
//				//p1s[c] = ImageInputdata[y_low*ImageInputstep + x_low];
//				//p2s[c] = ImageInputdata[y_low*ImageInputstep + x_up];
//				//p3s[c] = ImageInputdata[y_up*ImageInputstep + x_up];
//				//p4s[c] = ImageInputdata[y_up*ImageInputstep + x_low];
//				//
//				uchar* t1 = ImageInputdata + y_low * ImageInputstep + x_low;
//				p1s[c] = *t1;
//				p2s[c] = *(t1 + 1);
//				p3s[c] = *(t1 + ImageInputstep + 1);
//				p4s[c] = *(t1 + ImageInputstep);
//
//			}
//
//			////sse加速
//			//for (c = 0; c < int_MeasureLength1 - 3;c+=4) {
//			//	__m128 p1 = _mm_load_ps(p1s + c);
//			//	__m128 p2 = _mm_load_ps(p2s + c);
//			//	__m128 p3 = _mm_load_ps(p3s + c);
//			//	__m128 p4 = _mm_load_ps(p4s + c);
//			//	//
//			//	__m128 a = _mm_load_ps(as + c);
//			//	__m128 b = _mm_load_ps(bs + c);
//			//	__m128 a_1 = _mm_sub_ps(all1, a);
//			//	__m128 b_1 = _mm_sub_ps(all1, b);
//			//	//__m128 a_1 = _mm_load_ps((const float *)(a_1s + c));
//			//	//__m128 b_1 = _mm_load_ps((const float *)(b_1s + c));
//			//	
//			//	//
//			//	__m128 CaliperGrayval2_data = _mm_load_ps(CaliperGrayval2 + c);
//			//	//
//			//	__m128 temp1 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p1, b), _mm_mul_ps(p2, b_1)),a_1);
//			//	__m128 temp2 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(p4, b), _mm_mul_ps(p3, b_1)), a);
//			//	_mm_store_ps(CaliperGrayval2 + c,_mm_add_ps(_mm_add_ps(temp1, temp2), CaliperGrayval2_data));
//			//}
//			//for (; c < int_MeasureLength1; c++) {
//			//	float b_1 = 1 - bs[c];
//			//	//float b_1 = b_1s[c];
//			//	float grayvalReal = (1-as[c]) * (p1s[c] * bs[c] + p2s[c] * b_1) + as[c] * (p3s[c] * b_1 + p4s[c] * bs[c]);
//			//	CaliperGrayval2[c] += grayvalReal;
//			//}
//
//
//			//avx加速
//			for (c = 0; c < int_MeasureLength1 - 7; c += 8) {
//				__m256 p1 = _mm256_load_ps(p1s + c);
//				__m256 p2 = _mm256_load_ps(p2s + c);
//				__m256 p3 = _mm256_load_ps(p3s + c);
//				__m256 p4 = _mm256_load_ps(p4s + c);
//				//
//				__m256 a = _mm256_load_ps(as + c);
//				__m256 b = _mm256_load_ps(bs + c);
//				__m256 a_1 = _mm256_sub_ps(all1_256, a);
//				__m256 b_1 = _mm256_sub_ps(all1_256, b);
//				//
//				__m256 CaliperGrayval2_data = _mm256_load_ps(CaliperGrayval2 + c);
//				//
//				__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
//				__m256 temp2 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a);
//				_mm256_store_ps(CaliperGrayval2 + c, _mm256_add_ps(_mm256_add_ps(temp1, temp2), CaliperGrayval2_data));
//			}
//			for (; c < int_MeasureLength1; c++) {
//				float b_1 = 1 - bs[c];
//				float grayvalReal = (1 - as[c]) * (p1s[c] * bs[c] + p2s[c] * b_1) + as[c] * (p3s[c] * b_1 + p4s[c] * bs[c]);
//				CaliperGrayval2[c] += grayvalReal;
//			}
//		}
//	}
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//	//
//	for (int c = 0; c < int_MeasureLength1; c++) {
//		if (flag_warpAffine_mask[c] == 0) {
//			CaliperGrayval2[c] = -1;
//		}
//		else {
//			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
//		}
//	}
//
//
//
//
//	//【2】
//	newStartIndex = -1;
//	newEndIndex = -1;
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newStartIndex = i;
//			break;
//		}
//	}
//	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newEndIndex = i;
//			break;
//		}
//	}
//	//
//	if (newStartIndex <= int_MeasureLength1) {
//		for (int i = 0; i < newStartIndex; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
//		}
//	}
//	if (newEndIndex >= 0) {
//		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
//			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
//		}
//	}
//
//
//
//
//
//
//
//	//【5】计算差分数据，记录投影数据和差分数据
//	//[1]计算差分数据
//	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
//	//
//	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
//	if (ksizetemp > int_MeasureLength1) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
//	}
//	else if (int_MeasureLength1 > 3) {
//		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
//	}
//	else {
//		CaliperGrayval = CaliperGrayval2;
//	}
//	//[2]记录投影数据和差分数据
//	ProjectionFilteredValues.resize(int_MeasureLength1);
//	GradientValues.resize(int_MeasureLength1);
//	for (int i = 0; i < int_MeasureLength1; i++) {
//		ProjectionFilteredValues[i] = round(CaliperGrayval2[i]);
//		GradientValues[i] = CaliperGrayval[i];
//	}
//
//
//
//
//
//
//	//【6】根据阈值和极性条件计算取点结果
//	m_vEdgesResult.clear();
//	int index_start = max(2, newStartIndex);
//	int index_end = min(int_MeasureLength1 - 2, newEndIndex);
//	//
//	double m_pdStart_x = m_pdStart.x;
//	double m_pdStart_y = m_pdStart.y;
//	double sinangle = sin(dAngle);
//	double cosangle = cos(dAngle);
//	double dEdgex = 0, dEdgey = 0;
//	//
//	if (traslation == Translation::Positive) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (CaliperGrayval[i] >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//
//			}
//		}
//	}
//	else if (traslation == Translation::Negative) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (-CaliperGrayval[i] >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//	else {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (abs(CaliperGrayval[i]) >= m_nThreshold)
//			{
//				double vertexX;
//
//				//[实现1]执行抛物线拟合
//				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
//				//fitQuadraticCurve(xs, ys, vertexX);
//				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
//				float a = -y1 + 2 * y2 - y3;
//				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
//				vertexX = -b / a;
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001) {
//					dEdgex = m_pdStart_x;
//					dEdgey = m_pdStart_y - sinangle * vertexX;
//				}
//				else {
//					dEdgex = m_pdStart_x + cosangle * vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				//
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
//			}
//		}
//	}
//
//
//	//
//	std::free(p1s);
//	std::free(p2s);
//	std::free(p3s);
//	std::free(p4s);
//	std::free(as);
//	std::free(bs);
//	std::free(CaliperGrayval);
//	std::free(CaliperGrayval2);
//	std::free(flag_warpAffine_mask);
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return;
//
//}






//2023.12.07:精度达标稳定版本

//void CCalipers_Ins::GetEdgeFromCaliper(Mat& ImageInput, Translation traslation, Selection selection, double dAngle)
//{
//	int height = ImageInput.rows;
//	int width = ImageInput.cols;
//	//
//	RotatedRect rMaskRegion(CaliperResult.center, Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
//	vector<cv::Point2f> rRegionPoints = points_RotatedRect(rMaskRegion);
//	//
//	newStartIndex = 2;
//	newEndIndex = m_dMeasureLength1 - 2;
//	//【1】开始计算仿射变换后的卡尺数据
//	RotatedRect rMaskRegionTrans(cv::Point2d(m_dMeasureLength1 / 2, m_dMeasureLength2 / 2),
//		Size2f(m_dMeasureLength1, m_dMeasureLength2), RAD2DEG(0));
//	vector<cv::Point2f> rRegionPointsTrans = points_RotatedRect(rMaskRegionTrans);
//	//
//	vector<Point2f> src{ rRegionPoints[0] ,rRegionPoints[1] ,rRegionPoints[2] };
//	vector<Point2f> dst{ rRegionPointsTrans[0] ,rRegionPointsTrans[1] ,rRegionPointsTrans[2] };
//	//
//	Mat MInvert = cv::getAffineTransform(dst, src);
//	Eigen::Matrix<double, 2, 2> matrixtransform;
//	matrixtransform(0, 0) = MInvert.at<double>(0, 0);
//	matrixtransform(0, 1) = MInvert.at<double>(0, 1);
//	matrixtransform(1, 0) = MInvert.at<double>(1, 0);
//	matrixtransform(1, 1) = MInvert.at<double>(1, 1);
//	double translationX = MInvert.at<double>(0, 2);
//	double translationY = MInvert.at<double>(1, 2);
//	//
//	Mat CaliperGrayval1 = cv::Mat((int)round(m_dMeasureLength2), (int)round(m_dMeasureLength1), CV_8UC1, Scalar(0));
//	Mat result_warpAffine_mask = cv::Mat((int)round(m_dMeasureLength2), (int)round(m_dMeasureLength1), CV_8UC1, Scalar(1));
//	//
//	int temp, tempa, tempb;
//	if (ImageInput.type() == CV_8U) {
//		for (int r = 0; r < (int)round(m_dMeasureLength2); r++) {
//			uchar* data = CaliperGrayval1.ptr<uchar>(r);
//			for (int c = 0; c < (int)round(m_dMeasureLength1); c++) {
//				//
//				double x_ori, y_ori;
//				MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, matrixtransform, translationX, translationY);
//				//
//				int x_low, y_low, x_up, y_up;
//				if (x_ori - floor(x_ori) > 0.5) {
//					x_low = floor(x_ori);
//					x_up = floor(x_ori) + 1;
//				}
//				else {
//					x_low = floor(x_ori) - 1;
//					x_up = floor(x_ori);
//				}
//				if (y_ori - floor(y_ori) > 0.5) {
//					y_low = floor(y_ori);
//					y_up = floor(y_ori) + 1;
//				}
//				else {
//					y_low = floor(y_ori) - 1;
//					y_up = floor(y_ori);
//				}
//				//如果越界，设为0
//				if (x_low < 0 || y_low < 0 || x_up >= width || y_up >= height) {
//					result_warpAffine_mask.at<uchar>(r, c) = 0;
//					continue;
//				}
//				//
//				float a = abs(y_ori - (y_low + 0.5));
//				float b = abs(x_up + 0.5 - x_ori);
//				float p1 = ImageInput.at<uchar>(y_low, x_low);
//				float p2 = ImageInput.at<uchar>(y_low, x_up);
//				float p3 = ImageInput.at<uchar>(y_up, x_up);
//				float p4 = ImageInput.at<uchar>(y_up, x_low);
//				int grayvalReal = round(((1 - a)*(p2*(1 - b) + p1 * b) + a * (p3*(1 - b) + p4 * b)));
//				data[c] = grayvalReal;
//			}
//		}
//	}
//
//	//【2】
//	vector<int> flag_warpAffine_mask(CaliperGrayval1.cols);
//	Mat CaliperGrayval2(1, CaliperGrayval1.cols, CV_32FC1);
//	for (int c = 0; c < CaliperGrayval1.cols; c++) {
//		//[1]记录每列处于界内的像素个数
//		int masknums = 0;
//		double sumgrayval = 0;
//		for (int r = 0; r < CaliperGrayval1.rows; r++) {
//			if (result_warpAffine_mask.at<uchar>(r, c) != 0) {
//				masknums++;
//				sumgrayval += CaliperGrayval1.at<uchar>(r, c);
//			}
//		}
//		//
//		flag_warpAffine_mask[c] = masknums;
//		if (masknums > 0) {
//			CaliperGrayval2.at<float>(0, c) = sumgrayval / masknums;
//		}
//		else {
//			CaliperGrayval2.at<float>(0, c) = -1;
//		}
//	}
//	//
//	newStartIndex = -1;
//	newEndIndex = -1;
//	for (int i = 0; i < flag_warpAffine_mask.size(); i++) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newStartIndex = i;
//			break;
//		}
//	}
//	for (int i = flag_warpAffine_mask.size() - 1; i >= 0; i--) {
//		if (flag_warpAffine_mask[i] > 0) {
//			newEndIndex = i;
//			break;
//		}
//	}
//	//
//	if (newStartIndex <= CaliperGrayval2.cols) {
//		for (int i = 0; i < newStartIndex; i++) {
//			CaliperGrayval2.at<float>(0, i) = CaliperGrayval2.at<float>(0, newStartIndex);
//		}
//	}
//	if (newEndIndex >= 0) {
//		for (int i = newEndIndex; i < CaliperGrayval2.cols; i++) {
//			CaliperGrayval2.at<float>(0, i) = CaliperGrayval2.at<float>(0, newEndIndex);
//		}
//	}
//
//
//
//	//【5】计算投影数据
//	//输出项：ProjectionFilteredValues
//	float* CaliperGrayvaldata = CaliperGrayval2.ptr<float>(0);;
//	ProjectionFilteredValues.clear();
//	for (int i = 0; i < CaliperGrayval2.cols; i++) {
//		ProjectionFilteredValues.push_back(round(CaliperGrayvaldata[i]));
//	}
//
//
//	//【6】计算差分数据
//	Mat CaliperGrayval;
//	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
//	if (ksizetemp > CaliperGrayval2.cols) {
//		cv::filter2D(CaliperGrayval2, CaliperGrayval, CaliperGrayval2.depth(), this->kernal3);
//		//filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3);
//	}
//	else if (CaliperGrayval2.cols > 3) {
//		cv::filter2D(CaliperGrayval2, CaliperGrayval, CaliperGrayval2.depth(), this->kernal);
//		//filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal);
//	}
//	else {
//		CaliperGrayval = CaliperGrayval2.clone();
//	}
//
//	CaliperGrayvaldata = CaliperGrayval.ptr<float>(0);;
//	GradientValues.clear();
//	for (int i = 0; i < CaliperGrayval.cols; i++) {
//		GradientValues.push_back(CaliperGrayvaldata[i]);
//	}
//
//
//
//	//【6】
//	m_vpCandidate.clear();
//	m_vEdgesResult.clear();
//	double dEdgex, dEdgey;
//	//【6-1】满足阈值条件、极性条件
//	int index_start = max(2, newStartIndex);
//	int index_end = min(CaliperGrayval.cols - 2, newEndIndex);
//	if (traslation == Translation::Positive) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (CaliperGrayvaldata[i] >= m_nThreshold)
//			{
//				//执行抛物线拟合
//				vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayvaldata[i - 1],CaliperGrayvaldata[i],CaliperGrayvaldata[i + 1] };
//				double vertexX, vertexY;
//				fitQuadraticCurve(xs, ys, vertexX, vertexY);
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001)
//				{
//					dEdgex = m_pdStart.x;
//					dEdgey = m_pdStart.y - sin(dAngle) * vertexX;
//				}
//				else
//				{
//					dEdgex = m_pdStart.x + cos(dAngle)* vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayvaldata[i]);
//			}
//		}
//	}
//	else if (traslation == Translation::Negative) {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (-CaliperGrayvaldata[i] >= m_nThreshold)
//			{
//				//执行抛物线拟合
//				vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayvaldata[i - 1],CaliperGrayvaldata[i],CaliperGrayvaldata[i + 1] };
//				double vertexX, vertexY;
//				fitQuadraticCurve(xs, ys, vertexX, vertexY);
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001)
//				{
//					dEdgex = m_pdStart.x;
//					dEdgey = m_pdStart.y - sin(dAngle) * vertexX;
//				}
//				else
//				{
//					dEdgex = m_pdStart.x + cos(dAngle)* vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Nega.push_back(CaliperGrayvaldata[i]);
//			}
//		}
//	}
//	else {
//		for (int i = index_start; i < index_end; i++)
//		{
//			if (abs(CaliperGrayvaldata[i]) >= m_nThreshold)
//			{
//				//执行抛物线拟合
//				vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayvaldata[i - 1],CaliperGrayvaldata[i],CaliperGrayvaldata[i + 1] };
//				double vertexX, vertexY;
//				fitQuadraticCurve(xs, ys, vertexX, vertexY);
//				//
//				if (abs(dAngle - PI / 2) < 0.0001 || abs(dAngle - PI * 3 / 2) < 0.0001)
//				{
//					dEdgex = m_pdStart.x;
//					dEdgey = m_pdStart.y - sin(dAngle) * vertexX;
//				}
//				else
//				{
//					dEdgex = m_pdStart.x + cos(dAngle)* vertexX;
//					dEdgey = m_dK * dEdgex + m_dB;
//				}
//				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
//				EdgeGradient_Posi.push_back(CaliperGrayvaldata[i]);
//			}
//		}
//	}
//}

