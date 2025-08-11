#include"pch.h"
#include "FittingLine.h"
#include "Generic.h"




//【1】
FittingLine::FittingLine()
{
	m_dSigma = 1.0;
	m_nMaxiterations = 1000;
	m_nMissingPoints = 0;
	m_nFittingType = 0;
}


FittingLine::FittingLine(ParamNamesFittingLine param)
{
	m_dSigma = param.Sigma_FittingLine;
	m_nMaxiterations = param.Maxiterations_FittingLine;
	m_nMissingPoints = param.MissingPoints_FittingLine;
	m_nFittingType = param.FittingType_FittingLine;
}



void FittingLine::RansacLineFilter(const vector<cv::Point2d>& points, vector<cv::Point2d>&vpdExceptPoints)
{
	unsigned int n = points.size();
	if (n < 2) {
		return;
	}

	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point2d>vpdTemp;
	//int iterations = log(1 - 0.99) / (log(1 - (1.00 / n)))*10;
	m_nMaxiterations  = log(1 - 0.99) / (log(1 - (1.00 / n))) * 10;



	for (int k = 0; k < m_nMaxiterations; k++)
	{
		int i1 = 0, i2 = 0;
		while (i1 == i2)
		{
			i1 = random(n);
			i2 = random(n);
		}
		const cv::Point2d& p1 = points[i1];
		const cv::Point2d& p2 = points[i2];
		cv::Point2d vectorP21 = p2 - p1;
		vectorP21 *= 1. / norm(vectorP21);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			cv::Point2d vectorPi1 = points[i] - p1;
			double d = vectorPi1.y * vectorP21.x - vectorPi1.x * vectorP21.y;   //计算两个向量的cos值
			if (fabs(d) < m_dSigma)   //fabs:浮点数 x 的绝对值。
			{
				score += 1;
			}
			else
			{
				vpdTemp.push_back(points[i]);
			}
		}
		if (score > bestScore)
		{
			bestScore = score;
			vpdExceptPoints = vpdTemp;
		}
	}
}




//【3】直线拟合
bool FittingLine::fiterror() {
	Distances.clear();
	RMS = -1;
	for (int i = 0; i < PointsInput.size(); i++) {
		Distances.push_back(-1);
	}
	lineresult = InsLine(cv::Point2f(-1, -1), cv::Point2f(-1, -1));
	return false;
}


bool FittingLine::run() {
	int nSize = PointsInput.size();
	cv::Point2d pdStart = cv::Point2d(-1, -1);
	cv::Point2d pdEnd = cv::Point2d(-1, -1);
	vector<cv::Point2d> vpdExceptPoints;
	cv::Vec4f lines;
	vector<cv::Point2d> PointsFitting;
	//
	IfOnLineresult.clear();
	for (int i = 0; i < PointsInput.size(); i++) {
		IfOnLineresult.push_back(0);
	}
	lineresult = InsLine(cv::Point2d(-1, -1), cv::Point2d(-1, -1));
	//
	PointsFitting = PointsInput;
	if (nSize >= 2) {
		if (this->m_nFittingType == 0) {
			//默认采用丢失点数拟合
			vector<cv::Point2d> pointsused;
			bool flagfit = this->MissingPointsLineFilter(PointsInput, lineresult, pointsused);
			if (flagfit == true) {
				pdStart = lineresult.start;
				pdEnd = lineresult.getEnd();
				//
				for (int i = 0; i < PointsInput.size(); i++) {
					for (const cv::Point2d& point : pointsused) {
						if (insmathobject.distancepointpoint(point, PointsInput[i]) < 1e-6) {
							IfOnLineresult[i] = 1;
							break;
						}
					}
				}
			}
			else {
				return fiterror();
			}
		}
		else if (this->m_nFittingType == 1) {
			vector<cv::Point2d> pointsused;
			bool flagfit = this->MissingPointsLineFilter_ForceSave2Points(PointsInput, lineresult, pointsused);
			if (flagfit == true) {
				pdStart = lineresult.start;
				pdEnd = lineresult.getEnd();
				//
				for (int i = 0; i < PointsInput.size(); i++) {
					for (const cv::Point2d& point : pointsused) {
						if (insmathobject.distancepointpoint(point, PointsInput[i]) < 1e-6) {
							IfOnLineresult[i] = 1;
							break;
						}
					}
				}
			}
			else {
				return fiterror();
			}
		}
		else {
			if (nSize == 2) {
				if (insmathobject.distancepointpoint(PointsInput[0], PointsInput[1]) > 0.01) {
					pdStart = PointsInput[0];
					pdEnd = PointsInput[1];
					lineresult = InsLine(pdStart, pdEnd);
					for (int i = 0; i < PointsInput.size(); i++) {
						IfOnLineresult[i] = 1;
						break;
					}
				}
				else {
					Distances.clear();
					RMS = -1;
					for (int i = 0; i < PointsInput.size(); i++) {
						Distances.push_back(-1);
					}
					lineresult = InsLine(pdStart, pdEnd);
					return false;
				}
			}
			else {
				RansacLineFilter(PointsInput, vpdExceptPoints);              //sigma,最大迭代次数
			   //移出离群点
				for (const cv::Point2d& point : vpdExceptPoints) {
					for (int i = 0; i < nSize; i++) {
						if (point == PointsFitting[i]) {
							PointsFitting.erase(PointsFitting.begin() + i);
							break;
						}
					}
				}
				//判断哪些点参与了拟合
				for (int i = 0; i < PointsInput.size(); i++) {
					for (const cv::Point2d& point : PointsFitting) {
						if (insmathobject.distancepointpoint(point, PointsInput[i]) < 0.1) {
							IfOnLineresult[i] = 1;
							break;
						}
					}
				}
				//
				fitLine(PointsFitting, lines, cv::DIST_L2, 0, 0.01, 0.01);                      // 距离类型,距离参数,径向的精度参数,角度精度参数
				if (std::fabs(lines[0]) > 1e-6 || std::fabs(lines[1]) > 1e-6 || std::fabs(lines[2]) > 1e-6 || std::fabs(lines[3]) > 1e-6) {
					if (lines[0] > 0.0001) {
						double dK = lines[1] / lines[0];
						double dB = lines[3] - dK * lines[2];
						pdStart = cv::Point2d(PointsFitting[0].x, dK * (PointsFitting[0].x - lines[2]) + lines[3]);
						pdEnd = cv::Point2d(PointsFitting[PointsFitting.size() - 1].x, dK * (PointsFitting[PointsFitting.size() - 1].x - lines[2]) + lines[3]);
						lineresult = InsLine(pdStart, pdEnd);
					}
					else {
						pdStart = cv::Point2d(lines[2], lines[3]);
						pdEnd = cv::Point2d(lines[2], lines[3] + 100);
						lineresult = InsLine(pdStart, pdEnd);
					}
				}
				else {
					return fiterror();
				}
			}

		}
	}
	else {
		return fiterror();
	}
	lineresult = InsLine(pdStart, pdEnd);
	//lineresult.start = pdStart;
	//lineresult.end = pdEnd;
	//【3】开始计算拟合误差
	Distances.clear();
	RMS = 0;
	for (int i = 0; i < PointsInput.size(); i++) {
		//if (IfOnLineresult[i] != 0) {
		//	Distances.push_back(insmathobject.distancepointline(PointsInput[i].x, PointsInput[i].y, lineresult));
		//}
		//else {
		//	Distances.push_back(-1);
		//}
		Distances.push_back(insmathobject.distancepointline(PointsInput[i].x, PointsInput[i].y, lineresult));
	}
	double RMSPOW = 0;
	double RMSNum = 0;
	for (int i = 0; i < Distances.size(); i++) {
		if (Distances[i] > -0.5) {
			RMSNum++;
			RMSPOW += Distances[i] * Distances[i];
		}
	}
	RMS = sqrt(RMSPOW / RMSNum);
	return true;
}





//【4】参数设置
bool FittingLine::SetParameters(vector<cv::Point2d> points, ParamNamesFittingLine param)
{
	m_dSigma = param.Sigma_FittingLine;
	m_nMaxiterations = param.Maxiterations_FittingLine;
	m_nMissingPoints = param.MissingPoints_FittingLine;
	m_nFittingType = param.FittingType_FittingLine;
	//
	//PointsInput.clear();
	//PointsInput.insert(PointsInput.end(), points.begin(), points.end());
	PointsInput = points;
	//
	PointsInputNums = points.size();
	//
	return true;
}





double FittingLine::distancepointline_pow(double x, double y, InsLine line) {
	cv::Point2d pFoot;
	float k = 0.0;
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) < 0.0001)
	{
		pFoot.x = line.start.x;
		pFoot.y = y;
	}
	else {
		k = (end.y - line.start.y) * 1.0 / (end.x - line.start.x);
		float A = k;
		float B = -1.0;
		float C = line.start.y - k * line.start.x;

		pFoot.x = (B * B * x - A * B * y - A * C) / (A * A + B * B);
		pFoot.y = (A * A * y - A * B * x - B * C) / (A * A + B * B);
	}
	//
	return (pFoot.y - y)*(pFoot.y - y) + (pFoot.x - x)*(pFoot.x - x);
}




void FittingLine::distancepointline_pow(const std::vector<cv::Point2d>& points, InsLine line, double linek, float& distancepows) {
	int count = points.size();
	distancepows = 0;
	//
	float pFootx, pFooty;
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) < 0.0001)
	{
		pFootx = line.start.x;
		for (int i = 0; i < count; i++) {
			pFooty = points[i].y;
			distancepows += (pFooty - points[i].y)*(pFooty - points[i].y) + (pFootx - points[i].x)*(pFootx - points[i].x);
		}
	}
	else {
		float A = linek;
		float C = line.start.y - linek * line.start.x;
		float A2 = A * A;
		float AC = A * C;
		//
		for (int i = 0; i < count; i++) {
			pFootx = (points[i].x + A * points[i].y - AC) / (A2 + 1);
			pFooty = (A2 * points[i].y + A * points[i].x + C) / (A2 + 1);
			distancepows += pow((pFooty - points[i].y), 2) + pow((pFootx - points[i].x), 2);
		}

	}
	return;
}




 void FittingLine::distancepointline_pow_select(const std::vector<cv::Point2d>& points,vector<int>& missingindexed, InsLine line,
	double linek, float& distancepows,double minrms) {
	int count = points.size();
	distancepows = 0;
	//
	int indexmissing = 0;
	//
	float pFootx, pFooty;
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) < 0.0001)
	{
		pFootx = line.start.x;
		if (missingindexed.size()==0) {
			for (int i = 0; i < count; i++) {
				pFooty = points[i].y;
				distancepows += (pFooty - points[i].y)*(pFooty - points[i].y) + (pFootx - points[i].x)*(pFootx - points[i].x);
				if (distancepows> minrms) {
					return;
				}
			}
		}
		else {
			for (int i = 0; i < count; i++) {
				if (i == missingindexed[indexmissing]) {
					indexmissing++;
					continue;
				}
				//
				pFooty = points[i].y;
				distancepows += (pFooty - points[i].y)*(pFooty - points[i].y) + (pFootx - points[i].x)*(pFootx - points[i].x);
				if (distancepows > minrms) {
					return;
				}
			}
		}
		
	}
	else {
		float A = linek;
		float C = line.start.y - linek * line.start.x;
		float A2 = A * A;
		float AC = A * C;
		//
		if (missingindexed.size() == 0) {
			for (int i = 0; i < count; i++) {
				pFootx = (points[i].x + A * points[i].y - AC) / (A2 + 1);
				pFooty = (A2 * points[i].y + A * points[i].x + C) / (A2 + 1);
				distancepows += pow((pFooty - points[i].y), 2) + pow((pFootx - points[i].x), 2);
				if (distancepows > minrms) {
					return;
				}
			}
		}
		else {
			for (int i = 0; i < count; i++) {
				if (i == missingindexed[indexmissing]) {
					indexmissing++;
					continue;
				}
				//
				pFootx = (points[i].x + A * points[i].y - AC) / (A2 + 1);
				pFooty = (A2 * points[i].y + A * points[i].x + C) / (A2 + 1);
				distancepows += pow((pFooty - points[i].y), 2) + pow((pFootx - points[i].x), 2);
				if (distancepows > minrms) {
					return;
				}
			}
		}
	}
	return;
}




 void FittingLine::distancepointline_pow_select(const std::vector<cv::Point2d>& points, vector<int>& missingindexed, double linestartx,double linestarty,
	double linek, float& distancepows, double minrms) {
	int count = points.size();
	distancepows = 0;
	//
	int indexmissing = 0;
	//
	float pFootx, pFooty;
	if (linek >(MaxDouble-1))
	{
		pFootx = linestartx;
		if (missingindexed.size() == 0) {
			for (int i = 0; i < count; i++) {
				pFooty = points[i].y;
				distancepows += (pFooty - points[i].y)*(pFooty - points[i].y) + (pFootx - points[i].x)*(pFootx - points[i].x);
				if (distancepows > minrms) {
					return;
				}
			}
		}
		else {
			for (int i = 0; i < count; i++) {
				if (i == missingindexed[indexmissing]) {
					indexmissing++;
					continue;
				}
				//
				pFooty = points[i].y;
				distancepows += (pFooty - points[i].y)*(pFooty - points[i].y) + (pFootx - points[i].x)*(pFootx - points[i].x);
				if (distancepows > minrms) {
					return;
				}
			}
		}

	}
	else {
		float K = linek;
		float B = linestarty - linek * linestartx;
		//float sqrtK2 = std::sqrt(K*K + 1);
		float K2 = K * K;
		float KB = K * B;
		//
		if (missingindexed.size() == 0) {
			for (int i = 0; i < count; i++) {
				pFootx = (points[i].x + K * points[i].y - KB) / (K2 + 1);
				pFooty = (K2 * points[i].y + K * points[i].x + B) / (K2 + 1);
				distancepows += pow((pFooty - points[i].y), 2) + pow((pFootx - points[i].x), 2);
				//
				//distancepows += std::abs(K * points[i].x - points[i].y + B) / sqrtK2;
				if (distancepows > minrms) {
					return;
				}
			}
		}
		else {
			for (int i = 0; i < count; i++) {
				if (i == missingindexed[indexmissing]) {
					indexmissing++;
					continue;
				}
				//
				pFootx = (points[i].x + K * points[i].y - KB) / (K2 + 1);
				pFooty = (K2 * points[i].y + K * points[i].x + B) / (K2 + 1);
				distancepows += pow((pFooty - points[i].y), 2) + pow((pFootx - points[i].x), 2);
				//
				//distancepows += std::abs(K * points[i].x - points[i].y + B) / sqrtK2;
				if (distancepows > minrms) {
					return;
				}
			}
		}
	}
	return;
}





 void FittingLine::distancepointline_pow_select_save(const std::vector<cv::Point2d>& points, vector<int>& saveindexed, InsLine line,
	double linek, float& distancepows, double minrms) {
	int count = points.size();
	distancepows = 0;
	//
	int indexmissing = 0;
	//
	float pFootx, pFooty;
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) < 0.0001)
	{
		pFootx = line.start.x;
		for (int i = 0; i < saveindexed.size(); i++) {
			pFooty = points[saveindexed[i]].y;
			distancepows += (pFooty - points[saveindexed[i]].y)*(pFooty - points[saveindexed[i]].y) + (pFootx - points[saveindexed[i]].x)*(pFootx - points[saveindexed[i]].x);
			if (distancepows > minrms) {
				return;
			}
		}

	}
	else {
		float A = linek;
		float C = line.start.y - linek * line.start.x;
		float A2 = A * A;
		float AC = A * C;
		//
		for(int i = 0; i < saveindexed.size(); i++)
		{
			pFootx = (points[saveindexed[i]].x + A * points[saveindexed[i]].y - AC) / (A2 + 1);
			pFooty = (A2 * points[saveindexed[i]].y + A * points[saveindexed[i]].x + C) / (A2 + 1);
			distancepows += pow((pFooty - points[saveindexed[i]].y), 2) + pow((pFootx - points[saveindexed[i]].x), 2);
			if (distancepows > minrms) {
				return;
			}
		}
	}
	return;
}







//【5】

bool FittingLine::MissingPointsLineFilter_ForceSave2Points(const vector<cv::Point2d>& points, InsLine& line, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	pointsused.clear();
	//
	if (pointsnum >= 2) {
		this->m_nMissingPoints = min(pointsnum - 2, this->m_nMissingPoints);
		MissingPointsLineFilter(points, line, pointsused);
		return true;
	}
	return false;
}





//bool FittingLine::MissingPointsLineFilter(const vector<Point2f>& points, InsLine& line, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	if (pointsnum - this->m_nMissingPoints >= 2) {
//
//		//vector<vector<int>> permutations;
//		std::vector<int> current;
//		//
//		vector<vector<int>> missing_permutations;
//		//
//		generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//
//		//
//		vector<double> rmss;
//		vector<InsLine> lines;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < missing_permutations.size(); i++) {
//			vector<Point2f> pointsfittingtemp = points;
//			//
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
//			for (int index : missing_permutations[i]) {
//				if (index >= 0 && index < pointsfittingtemp.size()) {
//					pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
//				}
//			}
//			//
//			InsLine linetemp;
//			if (LeastSquareLineFilter(pointsfittingtemp, linetemp) == false) {
//				rmss.push_back(MaxDouble);
//				lines.push_back(linetemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			for (int k = 0; k < pointsfittingtemp.size(); k++) {
//				double ptemp;
//				rmstemp += abs(insmathobject.distancepointline(pointsfittingtemp[k].x, pointsfittingtemp[k].y, linetemp));
//
//			}
//			//
//			rmss.push_back(rmstemp);
//			lines.push_back(linetemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		line = lines[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		return true;
//	}
//
//	return false;
//}




//void FittingLine::fitLine2D_wods(const std::vector<Point2f>& points, vector<vector<int>> missing_permutations, vector<InsLine>& lineresults, vector<float>& rmss)
//{
//	int count_missing_permutations = missing_permutations.size();
//
//
//	lineresults.resize(count_missing_permutations);
//	rmss.resize(count_missing_permutations);
//
//	if (count_missing_permutations == 0) {
//		return;
//	}
//
//	int count = points.size();
//	double x = 0, y = 0, x2 = 0, y2 = 0, xy = 0;
//	float x_temp, y_temp, x2_temp, y2_temp, xy_temp;
//	float dx2, dy2, dxy;
//	int i, j;
//	float t;
//
//
//	float* x_index = new float[count];
//	float* y_index = new float[count];
//	float* x2_index = new float[count];
//	float* xy2_index = new float[count];
//	float* y2_index = new float[count];
//
//
//	for (int i = 0; i < count; i++)
//	{
//		x += points[i].x;
//		y += points[i].y;
//		x2 += points[i].x * points[i].x;
//		y2 += points[i].y * points[i].y;
//		xy += points[i].x * points[i].y;
//
//		//
//		x_index[i] = points[i].x;
//		y_index[i] = points[i].y;
//		x2_index[i] = points[i].x * points[i].x;
//		xy2_index[i] = points[i].y * points[i].y;
//		y2_index[i] = points[i].x * points[i].y;
//	}
//
//
//	int count_missing = missing_permutations[0].size();
//	int count_sum = count - count_missing;
//	int index;
//	//
//	float pointsfrontx = points[0].x;
//	float pointsbackx = points.back().x;
//
//	//
//	for (i = 0; i < count_missing_permutations; i++) {
//		x_temp = x;
//		y_temp = y;
//		x2_temp = x2;
//		y2_temp = y2;
//		xy_temp = xy;
//		for (j = 0; j < count_missing; j++) {
//			index = missing_permutations[i][j];
//			//
//			x_temp -= x_index[index];
//			y_temp -= y_index[index];
//			x2_temp -= x2_index[index];
//			y2_temp -= xy2_index[index];
//			xy_temp -= y2_index[index];
//		}
//		//
//		x_temp /= count_sum;
//		y_temp /= count_sum;
//		x2_temp /= count_sum;
//		y2_temp /= count_sum;
//		xy_temp /= count_sum;
//		//
//		dx2 = x2_temp - x_temp * x_temp;
//		dy2 = y2_temp - y_temp * y_temp;
//		dxy = xy_temp - x_temp * y_temp;
//		//
//		t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
//		float lines0 = (float)cos(t);
//		//
//		InsLine lineresult;
//		double dK;
//		if (std::fabs(lines0) > 0.0001) {
//			dK = (float)sin(t) / lines0;
//			lineresult = InsLine(x_temp, y_temp, std::atan(dK));
//		}
//		else {
//			lineresult = InsLine(x_temp, y_temp, PI / 2);
//		}
//		lineresults[i] = lineresult;
//		//
//		float rms = 0;
//		//
//		//distancepointline_pow(points, lineresult, dK, rms);
//		//for (j = 0; j < count_missing; j++) {
//		//	index = missing_permutations[i][j];
//		//	rms -= distancepointline_pow(points[index].x, points[index].y, lineresult);
//		//}
//		//
//		distancepointline_pow_select(points, missing_permutations[i], lineresult, dK, rms);
//		//
//		rmss[i] = rms;
//	}
//
//
//	delete[] x_index;;
//	delete[] y_index;
//	delete[] x2_index;
//	delete[] xy2_index;
//	delete[] y2_index;
//	return;
//}




void FittingLine::fitLine2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations,  vector<float>& rmss)
{
	int count_missing_permutations = missing_permutations.size();


	rmss.resize(count_missing_permutations);

	if (count_missing_permutations == 0) {
		return;
	}

	int count = points.size();
	long double x = 0, y = 0, x2 = 0, y2 = 0, xy = 0;
	double x_temp, y_temp, x2_temp, y2_temp, xy_temp;
	double dx2, dy2, dxy;
	int i, j;
	float t;

	//float* xs = new float[count];
	//float* ys = new float[count];


	double* x_index = new double[count];
	double* y_index = new double[count];
	double* x2_index = new double[count];
	double* xy2_index = new double[count];
	double* y2_index = new double[count];

	int count_missing = missing_permutations[0].size();
	int count_sum = count - count_missing;


	for (int i = 0; i < count; i++)
	{
		//xs[i] = points[i].x;
		//ys[i] = points[i].y;

		x += points[i].x / count_sum;
		y += points[i].y / count_sum;
		x2 += points[i].x * points[i].x / count_sum;
		y2 += points[i].y * points[i].y / count_sum;
		xy += points[i].x * points[i].y / count_sum;
		//
		x_index[i] = points[i].x / count_sum;
		y_index[i] = points[i].y / count_sum;
		x2_index[i] = points[i].x * points[i].x / count_sum;
		xy2_index[i] = points[i].y * points[i].y / count_sum;
		y2_index[i] = points[i].x * points[i].y / count_sum;
	}



	float minrms = MaxDouble;
	////【测试代码】所有点拟合直线计算出一个当前的minrms
	//dx2 = x2 - x * x;
	//dy2 = y2 - y * y;
	//dxy = xy - x * y;
	//t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
	//double dKall;
	//if (abs(dx2 - dy2) > 0.0001) {
	//	dKall = tan(t);
	//}
	//else {
	//	dKall = MaxDouble;
	//}
	//distancepointline_pow(points, InsLine(x_temp, y_temp, std::atan(dKall)), dKall, minrms);


	//
	int index;
	//
	for (i = 0; i < count_missing_permutations; i++) {
		//
		float rms = 0;
		//
		x_temp = x;
		y_temp = y;
		x2_temp = x2;
		y2_temp = y2;
		xy_temp = xy;
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			//
			x_temp -= x_index[index];
			y_temp -= y_index[index];
			x2_temp -= x2_index[index];
			y2_temp -= xy2_index[index];
			xy_temp -= y2_index[index];
		}
		//
		dx2 = x2_temp - x_temp * x_temp;
		dy2 = y2_temp - y_temp * y_temp;
		dxy = xy_temp - x_temp * y_temp;
		//
		t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
		//
		double dK;
		if (abs(dx2 - dy2) > 0.0001) {
			dK = tan(t);
		}
		else {
			dK = MaxDouble;
		}
		//
		distancepointline_pow_select(points, missing_permutations[i], x_temp,y_temp, dK, rms, minrms);
		if (rms < minrms) {
			minrms = rms;
		}
		//
		rmss[i] = rms;
	}


	delete[] x_index;;
	delete[] y_index;
	delete[] x2_index;
	delete[] xy2_index;
	delete[] y2_index;
	return;
}


void FittingLine::fitLine2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsLine>& lineresults, vector<float>& rmss)
{
	int count_missing_permutations = missing_permutations.size();


	lineresults.resize(count_missing_permutations);
	rmss.resize(count_missing_permutations);

	if (count_missing_permutations == 0) {
		return;
	}

	int count = points.size();
	long double x = 0, y = 0, x2 = 0, y2 = 0, xy = 0;
	long double x_temp, y_temp, x2_temp, y2_temp, xy_temp;
	float dx2, dy2, dxy;
	int i, j;
	float t;

	//vector<float> x_index(count);
	//vector<float> y_index(count);
	//vector<float> x2_index(count);
	//vector<float> xy2_index(count);
	//vector<float> y2_index(count);
	float* x_index = new float[count];
	float* y_index = new float[count];
	float* x2_index = new float[count];
	float* xy2_index = new float[count];
	float* y2_index = new float[count];

	int count_missing = missing_permutations[0].size();
	int count_sum = count - count_missing;


	for (int i = 0; i < count; i++)
	{
		x += points[i].x / count_sum;
		y += points[i].y / count_sum;
		x2 += points[i].x * points[i].x / count_sum;
		y2 += points[i].y * points[i].y / count_sum;
		xy += points[i].x * points[i].y / count_sum;

		//
		x_index[i] = points[i].x / count_sum;
		y_index[i] = points[i].y / count_sum;
		x2_index[i] = points[i].x * points[i].x / count_sum;
		xy2_index[i] = points[i].y * points[i].y / count_sum;
		y2_index[i] = points[i].x * points[i].y / count_sum;
	}



	int index;
	//
	float pointsfrontx = points[0].x;
	float pointsbackx = points.back().x;
	//
	double minrms = MaxDouble;
	//
	for (i = 0; i < count_missing_permutations; i++) {
		x_temp = x;
		y_temp = y;
		x2_temp = x2;
		y2_temp = y2;
		xy_temp = xy;
		for (j = 0; j < count_missing; j++) {
			index = missing_permutations[i][j];
			//
			x_temp -= x_index[index];
			y_temp -= y_index[index];
			x2_temp -= x2_index[index];
			y2_temp -= xy2_index[index];
			xy_temp -= y2_index[index];
		}
		//
		dx2 = x2_temp - x_temp * x_temp;
		dy2 = y2_temp - y_temp * y_temp;
		dxy = xy_temp - x_temp * y_temp;
		//
		t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
		float lines0 = (float)cos(t);
		//
		InsLine lineresult;
		double dK;
		if (std::fabs(lines0) > 0.0001) {
			dK = (float)sin(t) / lines0;
			lineresult = InsLine(x_temp, y_temp, t);
		}
		else {
			lineresult = InsLine(x_temp, y_temp, PI / 2);
		}
		lineresults[i] = lineresult;
		//
		////【问题版本】
		//float rms = 0;
		//distancepointline_pow_select(points, missing_permutations[i], lineresult, dK, rms, minrms);
		//if (rms < minrms) {
		//	minrms = rms;
		//}
		//rmss[i] = rms;


		//【原始版本】
		double rms = 0;
		int indexmissing = 0;
		for (int k = 0; k < points.size(); k++) {
			double ptemp;
			rms += abs(insmathobject.distancepointline(points[k].x, points[k].y, lineresult));
		}
		for (int k = 0; k < missing_permutations[i].size(); k++) {
			double ptemp;
			rms -= abs(insmathobject.distancepointline(points[missing_permutations[i][k]].x, points[missing_permutations[i][k]].y, lineresult));
		}
		rmss[i] = rms;

	}


	delete[] x_index;;
	delete[] y_index;
	delete[] x2_index;
	delete[] xy2_index;
	delete[] y2_index;
	return;
}





void FittingLine::fitLine2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<InsLine>& lineresults, vector<float>& rmss)
{
	int count_save_permutations = save_permutations.size();


	lineresults.resize(count_save_permutations);
	rmss.resize(count_save_permutations);

	if (count_save_permutations == 0) {
		return;
	}

	int count = points.size();
	float x_temp, y_temp, x2_temp, y2_temp, xy_temp;
	float dx2, dy2, dxy;
	int i, j;
	float t;


	float* x_index = new float[count];
	float* y_index = new float[count];
	float* x2_index = new float[count];
	float* xy2_index = new float[count];
	float* y2_index = new float[count];

	int count_save = save_permutations[0].size();
	int count_sum = count - count_save;
	double minrms = MaxDouble;

	//
	for (i = 0; i < count_save_permutations; i++) {
		vector<cv::Point2d> tempuse;
		for (int j = 0; j < save_permutations[i].size(); j++) {
			tempuse.push_back(points[save_permutations[i][j]]);
		}
		//
		InsLine lineresult;
		LeastSquareLineFilter(tempuse, lineresult);
		//
		lineresults[i] = lineresult;
		double dK;
		double angle_rad = insmathobject.normalizeAngle_2PI(lineresult.angle);
		if (std::abs(angle_rad - PI / 2.0) < 1e-6 || std::abs(angle_rad - PI / 2.0 * 3) < 1e-6) {
			dK = MaxDouble;
		}
		else {
			// 计算直线的斜率
			dK = std::tan(angle_rad);
		}
		//////【问题版本】
		//float rms = 0;
		//distancepointline_pow_select_save(points, save_permutations[i], lineresult, dK, rms, minrms);
		//if (rms < minrms) {
		//	minrms = rms;
		//}
		//rmss[i] = rms;

		//【原始版本】
		double rms = 0;
		for (int k = 0; k < save_permutations[i].size(); k++) {
			double ptemp;
			rms += abs(insmathobject.distancepointline(points[save_permutations[i][k]].x, points[save_permutations[i][k]].y, lineresult));
		}
		rmss[i] = rms;


	}


	delete[] x_index;;
	delete[] y_index;
	delete[] x2_index;
	delete[] xy2_index;
	delete[] y2_index;
	return;
}



void FittingLine::generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start) {
	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		generateCombinations(n, m - 1, current, combinations, i + 1);
		current.pop_back();
	}
}

void FittingLine::generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations) {
	// 如果当前组合数量已经达到最大限制，则直接返回
	if (combinations.size() >= maxCombinations) {
		return;
	}

	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		// 递归生成组合
		generateCombinations_forces(n, m - 1, current, combinations, i + 1, maxCombinations);
		current.pop_back();

		// 检查是否已经达到最大组合数量，如果是，则直接返回
		if (combinations.size() >= maxCombinations) {
			return;
		}
	}
}




//【组合数多时会卡死】低速全排列稳定版本：结果与康耐视一致

//bool FittingLine::MissingPointsLineFilter(const vector<Point2f>& points, InsLine& line, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	if (pointsnum - this->m_nMissingPoints >= 2) {
//
//		double start1 = static_cast<double>(getTickCount());
//		//
//		std::vector<int> current;
//		vector<vector<int>> missing_permutations;
//		//
//		//generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//		IterativeCombos(pointsnum, this->m_nMissingPoints,missing_permutations);
//		//
//		time1 = ((double)getTickCount() - start1) / getTickFrequency() * 1000;
//		start1 = static_cast<double>(getTickCount());
//		//
//		vector<float> rmss; 
//		//计算所有可能取点组合的rms
//		this->fitLine2D_wods(points, missing_permutations, rmss);
//
//
//		time2 = ((double)getTickCount() - start1) / getTickFrequency() * 1000;
//		start1 = static_cast<double>(getTickCount());
//
//
//
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		//
//
//		//line = lines[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		this->fitLine2D(pointsused, line);
//		//
//
//		time3 = ((double)getTickCount() - start1) / getTickFrequency() * 1000;
//		start1 = static_cast<double>(getTickCount());
//		return true;
//	}
//
//	return false;
//}



//【稳定版本，结果会有差别】丢失点数多时偷工减料加速版本：点数多与康耐视结果可能不一致

//bool FittingLine::MissingPointsLineFilter(const vector<Point2f>& points, InsLine& line, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	if (pointsnum - this->m_nMissingPoints >= 2) {
//		if (this->m_nMissingPoints<4) {
//			std::vector<int> current;
//			vector<vector<int>> missing_permutations;
//			//
//			generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//			//
//			vector<float> rmss;
//			vector<InsLine> lines;
//			//计算所有可能取点组合的rms
//			this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//			//取rms最小的组合
//			int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//			line = lines[index];
//			pointsused = points;
//			//
//			std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//			for (int index0 : missing_permutations[index]) {
//				if (index0 >= 0 && index0 < pointsused.size()) {
//					pointsused.erase(pointsused.begin() + index0);
//				}
//			}
//			return true;
//		}
//		else {
//			std::vector<int> current;
//			vector<vector<int>> missing_permutations;
//			//计算丢失三个点时的最优拟合结果
//			generateCombinations(pointsnum, 3, current, missing_permutations);
//			vector<float> rmss;
//			vector<InsLine> lines;
//			this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//			int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//			InsLine line_temp = lines[index];
//			vector<Point2f> pointsused_temp = points;
//			std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//			for (int index0 : missing_permutations[index]) {
//				if (index0 >= 0 && index0 < pointsused_temp.size()) {
//					pointsused_temp.erase(pointsused_temp.begin() + index0);
//				}
//			}
//			//计算pointsused_temp到line_temp的距离，对距离做从大到小排序
//			std::vector<std::pair<int, float>> distances_temp;
//			for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
//				distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, line_temp)));
//			}
//			std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//				return left.second > right.second;
//			});
//			//去除排序前this->m_nMissingPoints-3的点
//			vector<int> eraseindexes;
//			for (int index0 = 0; index0 < this->m_nMissingPoints - 3; index0++) {
//				eraseindexes.push_back(distances_temp[index0].first);
//			}
//			std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
//			for (int index0 : eraseindexes) {
//				if (index0 >= 0 && index0 < pointsused_temp.size()) {
//					pointsused_temp.erase(pointsused_temp.begin() + index0);
//				}
//			}
//			//
//			this->fitLine2D(pointsused_temp,line);
//			pointsused = pointsused_temp;
//			return true;
//		}
//		return true;
//	}
//
//	return false;
//}




//【03.21测试程序】
#include <numeric>
static vector<int> sort_indexes_as(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}



static vector<int> sort_indexes_ds(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] > v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}


//bool FittingLine::MissingPointsLineFilter(const vector<Point2f>& points, InsLine& line, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	line = InsLine();
//	//
//	if (pointsnum - this->m_nMissingPoints >= 2) {
//		if (this->m_nMissingPoints < pointsnum / 2) {                  //
//		//【1】保留的点较多
//
//			std::vector<int> current;
//			vector<vector<int>> missing_permutations;
//			bool flag;
//			generateCombinations_forces(pointsnum, this->m_nMissingPoints, current, missing_permutations, 0, 10000);
//			if (missing_permutations.size() >= 10000) {
//				flag = false;
//			}
//			else {
//				flag = true;
//			}
//			//
//			if (flag == true) {
//				std::vector<int> current;
//				vector<vector<int>> missing_permutations;
//				generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//				//
//				vector<float> rmss;
//				vector<InsLine> lines;
//				//计算所有可能取点组合的rms
//				this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//				//取rms最小的组合
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				line = lines[index];
//				pointsused = points;
//				//
//				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//				for (int index0 : missing_permutations[index]) {
//					if (index0 >= 0 && index0 < pointsused.size()) {
//						pointsused.erase(pointsused.begin() + index0);
//					}
//				}
//				return true;
//			}
//			else {
//				if (this->m_nMissingPoints < 4) {
//					//【特殊处理，先ransac再丢点】
//					vector<Point2f> ExceptPoints;
//					this->RansacLineFilter(points, ExceptPoints);
//					//
//					vector<Point2f> pointsusedtemp;
//					for (int i = 0; i < points.size(); i++) {
//						int j = 0;
//						for (; j < ExceptPoints.size(); j++) {
//							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
//								break;
//							}
//						}
//						if (j == ExceptPoints.size()) {
//							pointsusedtemp.push_back(points[i]);
//						}
//					}
//					//
//					InsLine lineresulttemp;
//					this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
//					//
//					vector<double> distancesexcept;
//					for (int a = 0; a < points.size(); a++) {
//						distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
//					}
//					vector<int> indexesadd = sort_indexes_as(distancesexcept);
//					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
//						pointsusedtemp.push_back(points[indexesadd[a]]);
//					}
//					pointsused = pointsusedtemp;
//					this->LeastSquareLineFilter(pointsused, line);
//					return true;
//				}
//				else {
//					current.clear();
//					missing_permutations.clear();
//					generateCombinations_forces(pointsnum, 3, current, missing_permutations, 0, 10000);
//					if (missing_permutations.size() >= 10000) {
//						flag = false;
//					}
//					else {
//						flag = true;
//					}
//					//
//					if (flag == true) {
//
//						//计算丢失三个点时的最优拟合结果
//						std::vector<int> current;
//						vector<vector<int>> missing_permutations;
//						generateCombinations(pointsnum, 3, current, missing_permutations);
//						//
//						vector<float> rmss;
//						vector<InsLine> lines;
//						//计算所有可能取点组合的rms
//						this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//						InsLine line_temp = lines[index];
//						vector<Point2f> pointsused_temp = points;
//						std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//						for (int index0 : missing_permutations[index]) {
//							if (index0 >= 0 && index0 < pointsused_temp.size()) {
//								pointsused_temp.erase(pointsused_temp.begin() + index0);
//							}
//						}
//
//
//						//testcode
//						line = line_temp;
//						pointsused = pointsused_temp;
//						return true;
//
//
//
//						//计算pointsused_temp到line_temp的距离，对距离做从大到小排序
//						std::vector<std::pair<int, float>> distances_temp;
//						for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
//							distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, line_temp)));
//						}
//						std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//							return left.second > right.second;
//						});
//						//去除排序前this->m_nMissingPoints-3的点
//						vector<int> eraseindexes;
//						for (int index0 = 0; index0 < this->m_nMissingPoints - 3; index0++) {
//							eraseindexes.push_back(distances_temp[index0].first);
//						}
//						std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
//						for (int index0 : eraseindexes) {
//							if (index0 >= 0 && index0 < pointsused_temp.size()) {
//								pointsused_temp.erase(pointsused_temp.begin() + index0);
//							}
//						}
//						//
//						this->LeastSquareLineFilter(pointsused_temp, line);
//						pointsused = pointsused_temp;
//						return true;
//					}
//					else {
//						//【特殊处理】
//						vector<Point2f> ExceptPoints;
//						this->RansacLineFilter(points, ExceptPoints);
//						//
//						vector<Point2f> pointsusedtemp;
//						for (int i = 0; i < points.size(); i++) {
//							int j = 0;
//							for (; j < ExceptPoints.size(); j++) {
//								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
//									break;
//								}
//							}
//							if (j == ExceptPoints.size()) {
//								pointsusedtemp.push_back(points[i]);
//							}
//						}
//						//
//						InsLine lineresulttemp;
//						this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
//						//
//						vector<double> distancesexcept;
//						for (int a = 0; a < points.size(); a++) {
//							distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
//						}
//						vector<int> indexesadd = sort_indexes_as(distancesexcept);
//						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
//							pointsusedtemp.push_back(points[indexesadd[a]]);
//						}
//						pointsused = pointsusedtemp;
//						this->LeastSquareLineFilter(pointsused, line);
//						return true;
//					}
//				}
//			}
//			return false;
//		}
//		else {
//			//【2】丢掉的点较多
//			std::vector<int> current;
//			vector<vector<int>> save_permutations;
//			bool flag;
//			//
//			generateCombinations_forces(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations, 0, 10000);
//			if (save_permutations.size() >= 10000) {
//				flag = false;
//			}
//			else {
//				flag = true;
//			}
//			//
//			if (flag == true) {
//				generateCombinations(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations);
//				//
//				vector<float> rmss;
//				vector<InsLine> lines;
//				//计算所有可能取点组合的rms
//				this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
//				//取rms最小的组合
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				line = lines[index];
//				pointsused = {};
//				//
//				for (int index0 : save_permutations[index]) {
//					pointsused.push_back(points[index0]);
//				}
//				return true;
//			}
//			else {
//				if (pointsnum - this->m_nMissingPoints < 4) {
//					//【特殊处理，先ransac再丢点】
//					vector<Point2f> ExceptPoints;
//					this->RansacLineFilter(points, ExceptPoints);
//					//
//					vector<Point2f> pointsusedtemp;
//					for (int i = 0; i < points.size(); i++) {
//						int j = 0;
//						for (; j < ExceptPoints.size(); j++) {
//							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
//								break;
//							}
//						}
//						if (j == ExceptPoints.size()) {
//							pointsusedtemp.push_back(points[i]);
//						}
//					}
//					//
//					InsLine lineresulttemp;
//					this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
//					//
//					vector<double> distancesexcept;
//					for (int a = 0; a < points.size(); a++) {
//						distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
//					}
//					vector<int> indexesadd = sort_indexes_as(distancesexcept);
//					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
//						pointsusedtemp.push_back(points[indexesadd[a]]);
//					}
//					pointsused = pointsusedtemp;
//					this->LeastSquareLineFilter(pointsused, line);
//					return true;
//				}
//				else {
//					current.clear();
//					save_permutations.clear();
//					generateCombinations_forces(pointsnum, 3, current, save_permutations, 0, 10000);
//					if (save_permutations.size() >= 10000) {
//						flag = false;
//					}
//					else {
//						flag = true;
//					}
//					//
//					if (flag == true) {
//						std::vector<int> current;
//						vector<vector<int>> save_permutations;
//						generateCombinations(pointsnum, 3, current, save_permutations);
//						vector<float> rmss;
//						vector<InsLine> lines;
//						this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
//						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//						InsLine line_temp = lines[index];
//						vector<Point2f> pointsused_temp = {};
//						for (int index0 : save_permutations[index]) {
//							pointsused_temp.push_back(points[index0]);
//						}
//						//获取未选中的点集
//						vector<Point2f> pointsnotused_temp = points;
//						std::sort(save_permutations[index].begin(), save_permutations[index].end(), std::greater<int>());
//						for (int index0 : save_permutations[index]) {
//							if (index0 >= 0 && index0 < pointsnotused_temp.size()) {
//								pointsnotused_temp.erase(pointsnotused_temp.begin() + index0);
//							}
//						}
//						//[2]逐个加点，每次加入距离line_temp最近的点再继续迭代
//						for (int i = 0; i < pointsnum - this->m_nMissingPoints - 4; i++) {
//							//计算pointsnotused_temp到line_temp的距离，对距离做从小到大排序
//							std::vector<std::pair<int, float>> distances_temp;
//							for (int index0 = 0; index0 < pointsnotused_temp.size(); index0++) {
//								distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsnotused_temp[index0].x, pointsnotused_temp[index0].y, line_temp)));
//							}
//							std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//								return left.second < right.second;
//							});
//							//pointsnotused_temp去除排序第一的点,pointsused_temp添加该点
//							pointsused_temp.push_back(pointsnotused_temp[distances_temp[0].first]);
//							pointsnotused_temp.erase(pointsnotused_temp.begin() + distances_temp[0].first);
//							this->fitLine2D(pointsused_temp, line_temp);
//						}
//						//
//						this->LeastSquareLineFilter(pointsused_temp, line);
//						pointsused = pointsused_temp;
//						return true;
//					}
//					else {
//						//【特殊处理】
//						vector<Point2f> ExceptPoints;
//						this->RansacLineFilter(points, ExceptPoints);
//						//
//						vector<Point2f> pointsusedtemp;
//						for (int i = 0; i < points.size(); i++) {
//							int j = 0;
//							for (; j < ExceptPoints.size(); j++) {
//								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
//									break;
//								}
//							}
//							if (j == ExceptPoints.size()) {
//								pointsusedtemp.push_back(points[i]);
//							}
//						}
//						//
//						InsLine lineresulttemp;
//						this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
//						//
//						vector<double> distancesexcept;
//						for (int a = 0; a < points.size(); a++) {
//							distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
//						}
//						vector<int> indexesadd = sort_indexes_as(distancesexcept);
//						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
//							pointsusedtemp.push_back(points[indexesadd[a]]);
//						}
//						pointsused = pointsusedtemp;
//						this->LeastSquareLineFilter(pointsused, line);
//						return true;
//					}
//				}
//			}
//			return false;
//		}
//	}
//	return false;
//
//}







bool FittingLine::MissingPointsLineFilter(const vector<cv::Point2d>& points, InsLine& line, vector<cv::Point2d>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2d> pointsfitting = points;
	//
	std::vector<int> current;
	vector<vector<int>> missing_permutations;
	bool flag;
	//
	pointsused.clear();
	//
	if (pointsnum - this->m_nMissingPoints >= 2) {
		if (this->m_nMissingPoints < pointsnum / 2) {                  
		     //【1】保留的点较多
					//
			current.clear();
			missing_permutations.clear();
			generateCombinations_forces(pointsnum, this->m_nMissingPoints, current, missing_permutations, 0, 10000);
			if (missing_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//【1】
			if (flag == true) {
				vector<float> rmss;
				vector<InsLine> lines;
				//计算所有可能取点组合的rms
				this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
				//取rms最小的组合
				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
				line = lines[index];
				pointsused = points;
				//
				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
				for (int index0 : missing_permutations[index]) {
					if (index0 >= 0 && index0 < pointsused.size()) {
						pointsused.erase(pointsused.begin() + index0);
					}
				}
				return true;
			}
			else {
				if (this->m_nMissingPoints >= 4) {
					current.clear();
					missing_permutations.clear();
					generateCombinations_forces(pointsnum, 3, current, missing_permutations, 0, 10000);
					if (missing_permutations.size() >= 10000) {
						flag = false;
					}
					else {
						flag = true;
					}
					//
					if (flag == true) {
						std::vector<int> current;
						vector<vector<int>> missing_permutations;
						//计算丢失三个点时的最优拟合结果
						generateCombinations(pointsnum, 3, current, missing_permutations,1);
						vector<float> rmss;
						vector<InsLine> lines;
						this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
						InsLine line_temp = lines[index];
						vector<cv::Point2d> pointsused_temp = points;
						std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
						for (int index0 : missing_permutations[index]) {
							if (index0 >= 0 && index0 < pointsused_temp.size()) {
								pointsused_temp.erase(pointsused_temp.begin() + index0);
							}
						}
						//计算pointsused_temp到line_temp的距离，对距离做从大到小排序
						std::vector<std::pair<int, float>> distances_temp;
						for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
							distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, line_temp)));
						}
						std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
							return left.second > right.second;
						});
						//去除排序前this->m_nMissingPoints-3的点
						vector<int> eraseindexes;
						for (int index0 = 0; index0 < this->m_nMissingPoints - 3; index0++) {
							eraseindexes.push_back(distances_temp[index0].first);
						}
						std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
						for (int index0 : eraseindexes) {
							if (index0 >= 0 && index0 < pointsused_temp.size()) {
								pointsused_temp.erase(pointsused_temp.begin() + index0);
							}
						}
						//
						this->fitLine2D(pointsused_temp, line);
						pointsused = pointsused_temp;
						return true;
					}
					else {
						//ransac
						//【特殊处理，先ransac再丢点】
						vector<cv::Point2d> ExceptPoints;
						this->RansacLineFilter(points, ExceptPoints);
						//
						vector<cv::Point2d> pointsusedtemp;
						for (int i = 0; i < points.size(); i++) {
							int j = 0;
							for (; j < ExceptPoints.size(); j++) {
								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
									break;
								}
							}
							if (j == ExceptPoints.size()) {
								pointsusedtemp.push_back(points[i]);
							}
						}
						//
						InsLine lineresulttemp;
						this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
						//
						vector<double> distancesexcept;
						for (int a = 0; a < points.size(); a++) {
							distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
						}
						//
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						pointsusedtemp.clear();
						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
							pointsusedtemp.push_back(points[indexesadd[a]]);
						}
						pointsused = pointsusedtemp;
						this->LeastSquareLineFilter(pointsused, line);
						return true;
					}
				}
				else {
					//ransac
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacLineFilter(points, ExceptPoints);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
								break;
							}
						}
						if (j == ExceptPoints.size()) {
							pointsusedtemp.push_back(points[i]);
						}
					}
					//
					InsLine lineresulttemp;
					this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
					//
					vector<double> distancesexcept;
					for (int a = 0; a < points.size(); a++) {
						distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
					}
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					//
					pointsusedtemp.clear();
					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
						pointsusedtemp.push_back(points[indexesadd[a]]);
					}
					pointsused = pointsusedtemp;
					this->LeastSquareLineFilter(pointsused, line);
					return true;
				}
			}
		}
		else {
			 //【2】丢掉的点较多
			std::vector<int> current;
			vector<vector<int>> save_permutations;
			bool flag;
			//
			generateCombinations_forces(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations, 0, 10000);
			if (save_permutations.size() >= 10000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true) {
				generateCombinations(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations,1);
				//
				vector<float> rmss;
				vector<InsLine> lines;
				//计算所有可能取点组合的rms
				this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
				//取rms最小的组合
				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
				line = lines[index];
				pointsused = {};
				//
				for (int index0 : save_permutations[index]) {
					pointsused.push_back(points[index0]);
				}
				return true;
			}
			else {
				if (pointsnum - this->m_nMissingPoints < 4) {
					//【特殊处理，先ransac再丢点】
					vector<cv::Point2d> ExceptPoints;
					this->RansacLineFilter(points, ExceptPoints);
					//
					vector<cv::Point2d> pointsusedtemp;
					for (int i = 0; i < points.size(); i++) {
						int j = 0;
						for (; j < ExceptPoints.size(); j++) {
							if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
								break;
							}
						}
						if (j == ExceptPoints.size()) {
							pointsusedtemp.push_back(points[i]);
						}
					}
					//
					InsLine lineresulttemp;
					this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
					//
					vector<double> distancesexcept;
					for (int a = 0; a < points.size(); a++) {
						distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
					}
					vector<int> indexesadd = sort_indexes_as(distancesexcept);
					//
					pointsusedtemp.clear();
					for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
						pointsusedtemp.push_back(points[indexesadd[a]]);
					}
					pointsused = pointsusedtemp;
					this->LeastSquareLineFilter(pointsused, line);
					return true;
				}
				else {
					current.clear();
					save_permutations.clear();
					generateCombinations_forces(pointsnum, 3, current, save_permutations, 0, 10000);
					if (save_permutations.size() >= 10000) {
						flag = false;
					}
					else {
						flag = true;
					}
					//
					if (flag == true) {
						std::vector<int> current;
						vector<vector<int>> save_permutations;
						generateCombinations(pointsnum, 3, current, save_permutations,1);
						vector<float> rmss;
						vector<InsLine> lines;
						this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
						int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
						InsLine line_temp = lines[index];
						vector<cv::Point2d> pointsused_temp = {};
						for (int index0 : save_permutations[index]) {
							pointsused_temp.push_back(points[index0]);
						}
						//获取未选中的点集
						vector<cv::Point2d> pointsnotused_temp = points;
						std::sort(save_permutations[index].begin(), save_permutations[index].end(), std::greater<int>());
						for (int index0 : save_permutations[index]) {
							if (index0 >= 0 && index0 < pointsnotused_temp.size()) {
								pointsnotused_temp.erase(pointsnotused_temp.begin() + index0);
							}
						}
						//[2]逐个加点，每次加入距离line_temp最近的点再继续迭代
						for (int i = 0; i < pointsnum - this->m_nMissingPoints - 3; i++) {
							//计算pointsnotused_temp到line_temp的距离，对距离做从小到大排序
							std::vector<std::pair<int, float>> distances_temp;
							for (int index0 = 0; index0 < pointsnotused_temp.size(); index0++) {
								distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsnotused_temp[index0].x, pointsnotused_temp[index0].y, line_temp)));
							}
							std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
								return left.second < right.second;
							});
							//pointsnotused_temp去除排序第一的点,pointsused_temp添加该点
							pointsused_temp.push_back(pointsnotused_temp[distances_temp[0].first]);
							pointsnotused_temp.erase(pointsnotused_temp.begin() + distances_temp[0].first);
							this->fitLine2D(pointsused_temp, line_temp);
						}
						//
						this->LeastSquareLineFilter(pointsused_temp, line);
						pointsused = pointsused_temp;
						return true;
					}
					else {
						//【特殊处理】
						vector<cv::Point2d> ExceptPoints;
						this->RansacLineFilter(points, ExceptPoints);
						//
						vector<cv::Point2d> pointsusedtemp;
						for (int i = 0; i < points.size(); i++) {
							int j = 0;
							for (; j < ExceptPoints.size(); j++) {
								if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
									break;
								}
							}
							if (j == ExceptPoints.size()) {
								pointsusedtemp.push_back(points[i]);
							}
						}
						//
						InsLine lineresulttemp;
						this->LeastSquareLineFilter(pointsusedtemp, lineresulttemp);
						//
						vector<double> distancesexcept;
						for (int a = 0; a < points.size(); a++) {
							distancesexcept.push_back(distancepointline_pow(points[a].x, points[a].y, lineresulttemp));
						}
						//
						pointsusedtemp.clear();
						vector<int> indexesadd = sort_indexes_as(distancesexcept);
						for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
							pointsusedtemp.push_back(points[indexesadd[a]]);
						}
						pointsused = pointsusedtemp;
						this->LeastSquareLineFilter(pointsused, line);
						return true;
					}
				}
			}
			return false;
		}
	}
	return false;

}









//测试版本【2024.03.14】：相较上面版本，超过3个丢失点数之后改为“丢点--拟合--丢点--拟合”的逐个丢点方式，且前向和后向分别计算


//
//bool FittingLine::MissingPointsLineFilter(const vector<Point2f>& points, InsLine& line, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	if (this->m_nMissingPoints < pointsnum / 2) {                  //
//		//【1】保留的点较多
//		if (pointsnum - this->m_nMissingPoints >= 2) {
//			if (this->m_nMissingPoints < 4) {
//				std::vector<int> current;
//				vector<vector<int>> missing_permutations;
//				//
//				generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//				//
//				vector<float> rmss;
//				vector<InsLine> lines;
//				//计算所有可能取点组合的rms
//				this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//				//取rms最小的组合
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				line = lines[index];
//				pointsused = points;
//				//
//				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//				for (int index0 : missing_permutations[index]) {
//					if (index0 >= 0 && index0 < pointsused.size()) {
//						pointsused.erase(pointsused.begin() + index0);
//					}
//				}
//				return true;
//			}
//			else {
//				std::vector<int> current;
//				vector<vector<int>> missing_permutations;
//				//[1]计算丢失三个点时的最优拟合结果
//				generateCombinations(pointsnum, 3, current, missing_permutations);
//				vector<float> rmss;
//				vector<InsLine> lines;
//				this->fitLine2D_wods_except(points, missing_permutations, lines, rmss);
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				InsLine line_temp = lines[index];
//				vector<Point2f> pointsused_temp = points;
//				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//				for (int index0 : missing_permutations[index]) {
//					if (index0 >= 0 && index0 < pointsused_temp.size()) {
//						pointsused_temp.erase(pointsused_temp.begin() + index0);
//					}
//				}
//				//[2]逐个丢点，每次丢出距离line_temp最远的点再继续迭代
//				for (int i = 0; i < this->m_nMissingPoints - 3;i++) {
//					//计算pointsused_temp到line_temp的距离，对距离做从大到小排序
//					std::vector<std::pair<int, float>> distances_temp;
//					for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
//						distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsused_temp[index0].x, pointsused_temp[index0].y, line_temp)));
//					}
//					std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//						return left.second > right.second;
//					});
//					//去除排序第一的点
//					pointsused_temp.erase(pointsused_temp.begin() + distances_temp[0].first);
//					this->fitLine2D(pointsused_temp, line_temp);
//				}
//				//
//				this->fitLine2D(pointsused_temp, line);
//				pointsused = pointsused_temp;
//				return true;
//			}
//			return true;
//		}
//	}
//	else {
//		//【2】丢失的点较多
//		if (pointsnum - this->m_nMissingPoints >= 2) {
//			if (pointsnum - this->m_nMissingPoints < 5) {
//				std::vector<int> current;
//				vector<vector<int>> save_permutations;
//				//
//				generateCombinations(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations);
//				//
//				vector<float> rmss;
//				vector<InsLine> lines;
//				//计算所有可能取点组合的rms
//				this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
//				//取rms最小的组合
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				line = lines[index];
//				pointsused = {};
//				//
//				for (int index0 : save_permutations[index]) {
//					pointsused.push_back(points[index0]);
//				}
//				return true;
//			}
//			else {
//				std::vector<int> current;
//				vector<vector<int>> save_permutations;
//				//[1]计算丢失三个点时的最优拟合结果
//				generateCombinations(pointsnum, 4, current, save_permutations);
//				vector<float> rmss;
//				vector<InsLine> lines;
//				this->fitLine2D_wods_save(points, save_permutations, lines, rmss);
//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//				InsLine line_temp = lines[index];
//				vector<Point2f> pointsused_temp = {};
//				for (int index0 : save_permutations[index]) {
//					pointsused_temp.push_back(points[index0]);
//				}
//				//获取未选中的点集
//				vector<Point2f> pointsnotused_temp = points;
//				std::sort(save_permutations[index].begin(), save_permutations[index].end(), std::greater<int>());
//				for (int index0 : save_permutations[index]) {
//					if (index0 >= 0 && index0 < pointsnotused_temp.size()) {
//						pointsnotused_temp.erase(pointsnotused_temp.begin() + index0);
//					}
//				}
//				//[2]逐个加点，每次加入距离line_temp最近的点再继续迭代
//				for (int i = 0; i < pointsnum - this->m_nMissingPoints - 4; i++) {
//					//计算pointsnotused_temp到line_temp的距离，对距离做从小到大排序
//					std::vector<std::pair<int, float>> distances_temp;
//					for (int index0 = 0; index0 < pointsnotused_temp.size(); index0++) {
//						distances_temp.push_back(std::make_pair(index0, distancepointline_pow(pointsnotused_temp[index0].x, pointsnotused_temp[index0].y, line_temp)));
//					}
//					std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
//						return left.second < right.second;
//					});
//					//pointsnotused_temp去除排序第一的点,pointsused_temp添加该点
//					pointsused_temp.push_back(pointsnotused_temp[distances_temp[0].first]);
//					pointsnotused_temp.erase(pointsnotused_temp.begin() + distances_temp[0].first);
//					this->fitLine2D(pointsused_temp, line_temp);
//				}
//				//
//				this->fitLine2D(pointsused_temp, line);
//				pointsused = pointsused_temp;
//				return true;
//			}
//			return true;
//		}
//	}
//	return false;
//}








// 最小二乘法拟合直线的函数
void FittingLine::fitLine2D(const std::vector<cv::Point2d>& points, vector<float>& line)
{
	int count = points.size();
	CV_Assert(count > 0);
	long double x = 0, y = 0, x2 = 0, y2 = 0, xy = 0, w = 0;
	long double dx2, dy2, dxy;
	int i;
	float t;


	for (i = 0; i < count; i += 1)
	{
		x += points[i].x;
		y += points[i].y;
		x2 += points[i].x * points[i].x;
		y2 += points[i].y * points[i].y;
		xy += points[i].x * points[i].y;
	}


	w = (float)count;
	x /= w;
	y /= w;
	x2 /= w;
	y2 /= w;
	xy /= w;

	dx2 = x2 - x * x;
	dy2 = y2 - y * y;
	dxy = xy - x * y;

	t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
	line[0] = (float)cos(t);
	line[1] = (float)sin(t);
	line[2] = (float)x;
	line[3] = (float)y;
}





void FittingLine::fitLine2D(const std::vector<cv::Point2d>& points, InsLine& lineresult)
{
	int count = points.size();
	CV_Assert(count > 0);
	long double x = 0, y = 0, x2 = 0, y2 = 0, xy = 0;
	long double dx2, dy2, dxy;
	int i;
	float t;


	for (i = 0; i < count; i += 1)
	{
		x += points[i].x;
		y += points[i].y;
		x2 += points[i].x * points[i].x;
		y2 += points[i].y * points[i].y;
		xy += points[i].x * points[i].y;
	}


	long double x_temp, y_temp, x2_temp, y2_temp, xy_temp;

	x_temp = x / count;
	y_temp = y / count;
	x2_temp = x2 / count;
	y2_temp = y2 / count;
	xy_temp = xy / count;

	dx2 = x2_temp - x_temp * x_temp;
	dy2 = y2_temp - y_temp * y_temp;
	dxy = xy_temp - x_temp * y_temp;


	t = (float)atan2(2 * dxy, dx2 - dy2) / 2;
	float lines[4];
	lines[0] = (float)cos(t);
	lines[1] = (float)sin(t);
	lines[2] = (float)x_temp;
	lines[3] = (float)y_temp;

	if (std::fabs(lines[0]) > 1e-6 || std::fabs(lines[1]) > 1e-6 || std::fabs(lines[2]) > 1e-6 || std::fabs(lines[3]) > 1e-6) {
		if (std::fabs(lines[0]) > 0.0001) {
			double dK = lines[1] / lines[0];
			double dB = lines[3] - dK * lines[2];
			cv::Point2d pdStart = cv::Point2d(points[0].x, dK * (points[0].x - lines[2]) + lines[3]);
			cv::Point2d pdEnd = cv::Point2d(points[points.size() - 1].x, dK * (points[points.size() - 1].x - lines[2]) + lines[3]);
			lineresult = InsLine(pdStart, pdEnd);
		}
		else {
			cv::Point2d pdStart = cv::Point2d(lines[2], lines[3]);
			cv::Point2d pdEnd = cv::Point2d(lines[2], lines[3] + 100);
			lineresult = InsLine(pdStart, pdEnd);
		}
	}


}






bool FittingLine::LeastSquareLineFilter(const vector<cv::Point2d>& points, InsLine& lineresult) {
	if (points.size() == 2) {
		if (insmathobject.distancepointpoint(points[0], points[1]) > 0.01) {
			lineresult = InsLine(points[0], points[1]);
			return true;
		}
		else {
			return false;
		}
	}
	else {
		fitLine2D(points, lineresult);
		return true;


		//vector<float> lines(4);
		//fitLine2D(points, lines);
		//if (std::fabs(lines[0]) > 1e-6 || std::fabs(lines[1]) > 1e-6 || std::fabs(lines[2]) > 1e-6 || std::fabs(lines[3]) > 1e-6) {
		//	if (std::fabs(lines[0]) > 0.0001) {
		//		double dK = lines[1] / lines[0];
		//		double dB = lines[3] - dK * lines[2];
		//		Point2f pdStart = Point2f(points[0].x, dK * (points[0].x - lines[2]) + lines[3]);
		//		Point2f pdEnd = Point2f(points[points.size() - 1].x, dK * (points[points.size() - 1].x - lines[2]) + lines[3]);
		//		lineresult = InsLine(pdStart, pdEnd);
		//		return true;
		//	}
		//	else {
		//		Point2f pdStart = Point2f(lines[2], lines[3]);
		//		Point2f pdEnd = Point2f(lines[2], lines[3] + 100);
		//		lineresult = InsLine(pdStart, pdEnd);
		//		return true;
		//	}
		//}
	}
	return false;
}