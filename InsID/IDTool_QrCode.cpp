#include"pch.h"
#include "IDTool.h"
#include "idassist.h"
#include "qrcodegen.hpp"
#include <opencv2/objdetect.hpp>
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>

//【1】
IDTool_QrCode::IDTool_QrCode() {
	//std::string path = R"(.\WechatQrCode\)";
	std::string path = "D:\\2-InsTools-editor\\vision_blob\\MainForm\\bin\\x64\\Debug\\WechatQrCode\\";
	detector = cv::wechat_qrcode::WeChatQRCode{
		path + "detect.prototxt",
		path + "detect.caffemodel",
		path + "sr.prototxt",
		path + "sr.caffemodel"
	};
	//
	m_iNumMax = 10;
	m_isizeMax = 50;
}





IDTool_QrCode::IDTool_QrCode(std::string path) {
	detector = cv::wechat_qrcode::WeChatQRCode{
		path + "detect.prototxt",
		path + "detect.caffemodel",
		path + "sr.prototxt",
		path + "sr.caffemodel"
	};
	//
	m_iNumMax = 10;
	m_isizeMax = 50;
}

IDTool_QrCode::IDTool_QrCode(const std::string path, int NumMax) {
	detector = cv::wechat_qrcode::WeChatQRCode{
	path + "detect.prototxt",
	path + "detect.caffemodel",
	path + "sr.prototxt",
	path + "sr.caffemodel"
	};
	//
	m_iNumMax = NumMax;
	m_isizeMax = 50;
}


bool IDTool_QrCode::SetParameters(ParamNamesID param) {
	m_iNumMax = param.m_iNumMax_ID;
	m_isizeMax = param.m_iMaxSize_ID;
	return true;
}



//角度矫正到-180和180之间
double normalizeDeg(double degree) {
	double candidate = degree;
	while (candidate > 180) candidate -= 360;
	while (candidate < -180) candidate += 360;
	return candidate;
}





//【2】QRCode-Wechat识别
bool IDTool_QrCode::Run() {
	//
	if (this->ImageInput.channels() == 3) {
		cvtColor(this->ImageInput, this->ImageInput, cv::COLOR_RGB2GRAY);
	}
	if (this->flagMask != 0) {
		this->ImageInput = this->ImageInput(this->maskrect.Trans()).clone();
	}
	if (this->ImageInput.cols == 0 || this->ImageInput.rows == 0) {
		return false;
	}

		//【无roi】
	Text.clear();
	Locates.clear();
	PPMs.clear();



	//【读码主程序】
	vector<cv::Mat> points;
	vector<std::string> reses;
	vector<cv::RotatedRect> idpolys;


	//[1]思路1：循环读码，每读到一个就遮挡这个位置，直到读不出码
	//cv::Mat imageinput = this->ImageInput.clone();
	//int flaggoon = 1;
	//while (flaggoon > 0) {
	//	vector<cv::Mat> point_temp = {};
	//	std::vector<std::string> res_temp = detector.detectAndDecode(imageinput, point_temp);
	//	//
	//	if (res_temp.size()>0) {
	//		for (int i = 0; i < res_temp.size(); i++) {
	//			//记录当前结果
	//			points.push_back(point_temp[i]);
	//			reses.push_back(res_temp[i]);
	//			//涂黑当前qr码
	//			cv::Point pt1 = point_temp[i].at<cv::Point2f>(0, 0);
	//			cv::Point pt2 = point_temp[i].at<cv::Point2f>(1, 0);
	//			cv::Point pt3 = point_temp[i].at<cv::Point2f>(2, 0);
	//			cv::Point pt4 = point_temp[i].at<cv::Point2f>(3, 0);
	//			vector<cv::Point> point{ pt1,pt2,pt3,pt4 };
	//			idpolys.push_back(cv::minAreaRect(point));
	//			//
	//			cv::fillPoly(imageinput, point, 255);
	//		}
	//	}
	//	else {
	//		flaggoon = 0;
	//	}
	//}


	//[2]思路2：滑块读图
	int height = this->ImageInput.rows;
	int width = this->ImageInput.cols;
	//
	int cutheight = m_isizeMax * 5;
	int cutwidth = m_isizeMax * 5;
	int overlapsize = m_isizeMax * 1.5;
	//
	for (int r = 0; r < height; r += cutheight) {
		for (int c = 0; c < width; c += cutwidth) {
			//
			int offsetx = max(0, c - overlapsize);
			int offsety = max(0, r - overlapsize);
			//
			cv::Rect part(offsetx, offsety, min(cutwidth + overlapsize, width - offsetx), min(cutheight + overlapsize, height - offsety));
			cv::Mat imageinput = this->ImageInput(part).clone();
			//
			try {
				vector<cv::Mat> point_temp = {};
				std::vector<std::string> res_temp = detector.detectAndDecode(imageinput, point_temp);
				//
				for (int i = 0; i < res_temp.size(); i++) {
					//记录当前结果
					points.push_back(point_temp[i]);
					reses.push_back(res_temp[i]);
					//涂黑当前qr码
					cv::Point2f pt1 = point_temp[i].at<cv::Point2f>(0, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt2 = point_temp[i].at<cv::Point2f>(1, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt3 = point_temp[i].at<cv::Point2f>(2, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt4 = point_temp[i].at<cv::Point2f>(3, 0) + cv::Point2f(offsetx, offsety);
					////【1】实现方式1
					vector<cv::Point> point{ pt1,pt2,pt3,pt4 };
					cv::RotatedRect boundingbox = cv::minAreaRect(point);
					//方向判断：
					double targetAngle = normalizeDeg(RAD2DEG(insmathobject.AnglePointPoint(pt1.x, pt1.y, pt2.x, pt2.y)));
					double rectAngle = boundingbox.angle;
					double width = boundingbox.size.width;
					double height = boundingbox.size.height;
					if (width < height) {
						rectAngle = boundingbox.angle;  // 无需调整宽高
					}
					else {
						rectAngle = boundingbox.angle + 90;
						std::swap(width, height);
					}
					std::vector<double> candidates = { rectAngle, rectAngle + 90, rectAngle + 180, rectAngle + 270 };
					for (auto& candidate : candidates) {
						candidate = normalizeDeg(candidate);
					}
					// 选择最接近目标角度的候选角度
					double bestAngle = candidates[0];
					double minDiff = std::abs(bestAngle - targetAngle);
					for (double candidate : candidates) {
						double diff = std::abs(candidate - targetAngle);
						if (diff < minDiff) {
							minDiff = diff;
							bestAngle = candidate;
						}
					}
					// 设置最优角度并根据需要交换宽高
					boundingbox.angle = bestAngle;
					if (bestAngle == rectAngle + 90 || bestAngle == rectAngle + 270) {
						std::swap(boundingbox.size.width, boundingbox.size.height);
					}
					//
					boundingbox.center.x += this->offsetMaskCut_x;
					boundingbox.center.y += this->offsetMaskCut_y;
					idpolys.push_back(boundingbox);



					////【2】实现方式2
					//float widthori = insmathobject.distancepointpoint(pt1, pt2);
					//float heightori = insmathobject.distancepointpoint(pt2, pt3);
					//idpolys.push_back(cv::RotatedRect(cv::Point2f(0.25*(pt1.x + pt2.x + pt3.x + pt4.x), 0.25*(pt1.y + pt2.y + pt3.y + pt4.y)),
					//	cv::Size2f(widthori, heightori),
					//	RAD2DEG(insmathobject.AnglePointPoint(pt1.x, pt1.y, pt2.x, pt2.y))));
				}
			}
			catch (...) {
				continue;
			}
		}
	}




	//【非极大值抑制】
	int CadidateAmount = reses.size();
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;                              //        未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			cv::Point2f Center1 = idpolys[Y].center;
			float Angle1 = -idpolys[Y].angle * PI / 180.0f;                        //        在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmountT; X++)
			{
				cv::Point2f Center2 = idpolys[X].center;
				float Angle2 = -idpolys[X].angle * PI / 180.0f;
				//计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(idpolys[Y].size.width), (int)(idpolys[Y].size.height), Angle1,
					Center2, (int)(idpolys[X].size.width), (int)(idpolys[X].size.height), Angle2);

				// IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = idpolys[Y].size.width * idpolys[Y].size.height + idpolys[X].size.width * idpolys[X].size.height - OverlapArea;
				if (OverlapArea > UnionArea * 0.5 ||
					insmathobject.distancepointpoint(Center1.x, Center1.y, Center2.x, Center2.y) < 0.5*min(min(idpolys[Y].size.width, idpolys[Y].size.height), min(idpolys[X].size.width, idpolys[X].size.height)))
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				points[ValidAmountT] = points[Y];
				reses[ValidAmountT] = reses[Y];
				idpolys[ValidAmountT] = idpolys[Y];
				//
				ValidAmountT++;
			}
		}
		CadidateAmount = ValidAmountT;
	}






	// 结果叠加
	if (CadidateAmount > 0) {
		for (int idx = 0; idx < CadidateAmount && idx < m_iNumMax; idx++) {
			this->Locates.push_back(idpolys[idx]);
			this->Text.push_back(reses[idx]);
			this->PPMs.push_back(-1);
		}
		return true;
	}
	else {
		return false;
	}
	return true;
}




//true:顺时针 false:逆时针
bool isClockwise(const std::vector<cv::Point2f>& points) {
	if (points.size() != 4) {
		throw std::invalid_argument("The input must contain exactly 4 points.");
	}

	// 计算叉积
	float crossProductSum = 0.0f;
	for (int i = 0; i < 4; ++i) {
		const cv::Point2f& p0 = points[i];
		const cv::Point2f& p1 = points[(i + 1) % 4];

		// 计算从 p0 到 p1 的向量叉积
		crossProductSum += (p1.x - p0.x) * (p1.y + p0.y);
	}

	// 若叉积和为负，顺时针；否则逆时针
	return crossProductSum < 0;
}






bool IDTool_QrCode::Run_forcheckboard() {

	start = static_cast<double>(cv::getTickCount());
	//
	if (this->ImageInput.channels() == 3) {
		cvtColor(this->ImageInput, this->ImageInput, cv::COLOR_RGB2GRAY);
	}
	//
	int height = this->ImageInput.rows;
	int width = this->ImageInput.cols;
	//
	this->Text.clear();
	this->Locates.clear();
	this->LocatePointss.clear();
	this->PPMs.clear();
	//this->Matrixes.clear();
	this->IfFlips.clear();

	//【checkboard预处理】滑窗计算码尺寸
	int firstsize = 1000;
	int firstoverlapsize = 500;
	for (int r = 0; r < height; r += firstsize) {
		for (int c = 0; c < width; c += firstsize) {
			//
			int offsetx = max(0, c - firstoverlapsize);
			int offsety = max(0, r - firstoverlapsize);
			//
			cv::Rect part(offsetx, offsety, min(firstsize + firstoverlapsize, width - offsetx), min(firstsize + firstoverlapsize, height - offsety));
			cv::Mat imageinput = this->ImageInput(part).clone();
			//
			try {
				vector<cv::Mat> point_temp = {};
				std::vector<std::string> res_temp = detector.detectAndDecode(imageinput, point_temp);
				if (res_temp.size()>0) {
					cv::Point2f pt1 = point_temp[0].at<cv::Point2f>(0, 0);
					cv::Point2f pt3 = point_temp[0].at<cv::Point2f>(2, 0);
					this->m_isizeMax = insmathobject.distancepointpoint(pt1.x, pt1.y, pt3.x, pt3.y);
					break;
				}
			}
			catch (...) {
				continue;
			}
		}
	}



	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//【读码主程序】
	vector<cv::Mat> points;
	vector<std::string> reses;
	vector<cv::RotatedRect> idpolys;
	vector<vector<cv::Point2f>> idpoints;
	//vector<cv::Mat> matrixes;
	vector<int> ifflips;

	//
	int cutheight = m_isizeMax * 4;
	int cutwidth = m_isizeMax * 4;
	int overlapsize = m_isizeMax * 1.1;
	//
	for (int r = 0; r < height; r += cutheight) {
		for (int c = 0; c < width; c += cutwidth) {
			//
			int offsetx = max(0, c - overlapsize);
			int offsety = max(0, r - overlapsize);
			//
			cv::Rect part(offsetx, offsety, min(cutwidth + overlapsize, width - offsetx), min(cutheight + overlapsize, height - offsety));
			cv::Mat imageinput = this->ImageInput(part).clone();
			//
			try {
				vector<cv::Mat> point_temp = {};
				std::vector<std::string> res_temp = detector.detectAndDecode(imageinput, point_temp);
				//
				for (int i = 0; i < res_temp.size(); i++) {
					//记录当前结果
					points.push_back(point_temp[i]);
					reses.push_back(res_temp[i]);
					//计算包围框
					cv::Point2f pt1 = point_temp[i].at<cv::Point2f>(0, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt2 = point_temp[i].at<cv::Point2f>(1, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt3 = point_temp[i].at<cv::Point2f>(2, 0) + cv::Point2f(offsetx, offsety);
					cv::Point2f pt4 = point_temp[i].at<cv::Point2f>(3, 0) + cv::Point2f(offsetx, offsety);
					////【1】实现方式1
					vector<cv::Point> point{ pt1,pt2,pt3,pt4 };
					cv::RotatedRect boundingbox = cv::minAreaRect(point);
					//方向判断：
					double targetAngle = normalizeDeg(RAD2DEG(insmathobject.AnglePointPoint(pt1.x, pt1.y, pt2.x, pt2.y)));
					double rectAngle = boundingbox.angle;
					double width = boundingbox.size.width;
					double height = boundingbox.size.height;
					if (width < height) {
						rectAngle = boundingbox.angle;  // 无需调整宽高
					}
					else {
						rectAngle = boundingbox.angle + 90;
						std::swap(width, height);
					}
					std::vector<double> candidates = { rectAngle, rectAngle + 90, rectAngle + 180, rectAngle + 270 };
					for (auto& candidate : candidates) {
						candidate = normalizeDeg(candidate);
					}
					// 选择最接近目标角度的候选角度
					double bestAngle = candidates[0];
					double minDiff = std::abs(bestAngle - targetAngle);
					for (double candidate : candidates) {
						double diff = std::abs(candidate - targetAngle);
						if (diff < minDiff) {
							minDiff = diff;
							bestAngle = candidate;
						}
					}
					// 设置最优角度并根据需要交换宽高
					boundingbox.angle = bestAngle;
					if (bestAngle == rectAngle + 90 || bestAngle == rectAngle + 270) {
						std::swap(boundingbox.size.width, boundingbox.size.height);
					}
					//
					idpolys.push_back(boundingbox);
					//
					float widthori = boundingbox.size.width;
					float heightori = boundingbox.size.height;

					////【2】实现2
					//float widthori = insmathobject.distancepointpoint(pt1, pt2);
					//float heightori = insmathobject.distancepointpoint(pt2, pt3);
					//idpolys.push_back(cv::RotatedRect(cv::Point2f(0.25*(pt1.x+ pt2.x+ pt3.x+pt4.x), 0.25*(pt1.y + pt2.y + pt3.y + pt4.y)),
					//	                              cv::Size2f(widthori, heightori),
					//	                              RAD2DEG(insmathobject.AnglePointPoint(pt1.x, pt1.y, pt2.x, pt2.y))));
					//计算仿射矩阵
					//vector<cv::Point2f> pointori{ cv::Point2f(0,0),cv::Point2f(widthori,0),cv::Point2f(widthori,heightori)};
					vector<cv::Point2f> pointnew{ pt1 ,pt2,pt3 };
					//cv::Mat affineMatrix = cv::getAffineTransform(pointori, pointnew);
					//// 将 2x3 矩阵转换为 3x3 矩阵
					//cv::Mat affineMatrix3x3 = cv::Mat::zeros(3, 3, CV_64F);
					//affineMatrix.copyTo(affineMatrix3x3(cv::Rect(0, 0, 3, 2)));
					//affineMatrix3x3.at<double>(2, 2) = 1.0;
					////
					//matrixes.push_back(affineMatrix3x3);

					//
					pointnew.push_back(pt4);
					idpoints.push_back(pointnew);
					ifflips.push_back(isClockwise(pointnew));
				}
			}
			catch (...) {
				continue;
			}
		}
	}



	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());





	//【非极大值抑制】
	int CadidateAmount = reses.size();
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;                              //        未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			cv::Point2f Center1 = idpolys[Y].center;
			float Angle1 = -idpolys[Y].angle * PI / 180.0f;                        //        在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmountT; X++)
			{
				cv::Point2f Center2 = idpolys[X].center;
				float Angle2 = -idpolys[X].angle * PI / 180.0f;
				//计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(idpolys[Y].size.width), (int)(idpolys[Y].size.height), Angle1,
					Center2, (int)(idpolys[X].size.width), (int)(idpolys[X].size.height), Angle2);

				// IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = idpolys[Y].size.width * idpolys[Y].size.height + idpolys[X].size.width * idpolys[X].size.height - OverlapArea;
				if (OverlapArea > UnionArea * 0.5 ||
					insmathobject.distancepointpoint(Center1.x, Center1.y, Center2.x, Center2.y) < 0.5*min(min(idpolys[Y].size.width, idpolys[Y].size.height), min(idpolys[X].size.width, idpolys[X].size.height)))
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				points[ValidAmountT] = points[Y];
				reses[ValidAmountT] = reses[Y];
				idpolys[ValidAmountT] = idpolys[Y];
				//matrixes[ValidAmountT] =  matrixes[Y];
				idpoints[ValidAmountT] = idpoints[Y];
				ifflips[ValidAmountT] = ifflips[Y];
				//
				ValidAmountT++;
			}
		}
		CadidateAmount = ValidAmountT;
	}


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	// 结果叠加
	if (CadidateAmount > 0) {
		for (int idx = 0; idx < CadidateAmount && idx < m_iNumMax; idx++) {
			this->Locates.push_back(idpolys[idx]);
			this->Text.push_back(reses[idx]);
			this->PPMs.push_back(-1);
			//this->Matrixes.push_back(matrixes[idx]);
			this->LocatePointss.push_back(idpoints[idx]);
			this->IfFlips.push_back(ifflips[idx]);
		}
		return true;
	}
	else {
		return false;
	}
	return true;
}





//【3】生成qr码
cv::Mat IDTool_QrCode::genQRCode(std::string text, int scale, int&size) {
	qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::LOW);
	size = qr.getSize();
	//
	cv::Mat qrImage(size * scale, size * scale, CV_8UC1, cv::Scalar(255));
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			if (qr.getModule(x, y)) {
				cv::rectangle(qrImage, cv::Point(x * scale, y * scale), cv::Point((x + 1) * scale - 1, (y + 1) * scale - 1), cv::Scalar(0), cv::FILLED);
			}
		}
	}
	//
	return qrImage;

}




static void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, Eigen::Matrix<double, 2, 2> matrixtransform, double translationX, double translationY) {
	Eigen::Matrix<double, 2, 1> input = { inputPointx,inputPointy };
	Eigen::Matrix<double, 2, 1> transXY = { translationX,translationY };
	Eigen::Matrix<double, 2, 1> inputmapped = matrixtransform * input + transXY;
	outputPointx = inputmapped(0, 0);
	outputPointy = inputmapped(1, 0);

}





void IDTool_QrCode::paintQRCode(cv::Mat& qrImage, std::string text, int scale, cv::Point2d center, double angle) {
	//[1]创建qr图
	qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::LOW);
	int size = qr.getSize();
	cv::Mat qrImage_cut(size * scale, size * scale, CV_8UC1, cv::Scalar(255));
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			if (qr.getModule(x, y)) {
				cv::rectangle(qrImage_cut, cv::Point(x * scale, y * scale), cv::Point((x + 1) * scale - 1, (y + 1) * scale - 1), cv::Scalar(0), cv::FILLED);
			}
		}
	}
	int heightcut = qrImage_cut.rows;
	int widthcut = qrImage_cut.cols;
	//[2]贴在指定的位置上
	vector<cv::Point2f> src{ cv::Point2f(0, 0),cv::Point2f(widthcut, 0) ,cv::Point2f(widthcut, heightcut) };
	//
	vector<cv::Point2f> pointsrotatedrect = points_RotatedRect(cv::RotatedRect(center, cv::Size(widthcut, heightcut), RAD2DEG(angle)));
	vector<cv::Point2f> dst = { pointsrotatedrect[0],  pointsrotatedrect[1],  pointsrotatedrect[2] };
	//
	cv::Mat M = cv::getAffineTransform(src, dst);
	cv::Mat MInvert = cv::getAffineTransform(dst, src);
	Eigen::Matrix<double, 2, 2> matrixtransform;
	matrixtransform(0, 0) = MInvert.at<double>(0, 0);
	matrixtransform(0, 1) = MInvert.at<double>(0, 1);
	matrixtransform(1, 0) = MInvert.at<double>(1, 0);
	matrixtransform(1, 1) = MInvert.at<double>(1, 1);
	double translationX = MInvert.at<double>(0, 2);
	double translationY = MInvert.at<double>(1, 2);
	//
	int height = qrImage.rows;
	int width = qrImage.cols;
	//
	cv::Mat imagemask(height, width, CV_8UC1, cv::Scalar(0));
	vector<cv::Point> pointsrotatedrect_i = { cv::Point(pointsrotatedrect[0]), cv::Point(pointsrotatedrect[1]),
		cv::Point(pointsrotatedrect[2]),  cv::Point(pointsrotatedrect[3]) };
	cv::fillPoly(imagemask, pointsrotatedrect_i, 1);
	for (int r = 0; r < height; r++) {
		uchar* datamask = imagemask.ptr<uchar>(r);
		uchar* data = qrImage.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (datamask[c] != 0) {
				double x_ori, y_ori;
				MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, matrixtransform, translationX, translationY);
				//
				int x = round(x_ori);
				int y = round(y_ori);
				//
				//填充常数
				if ((x < 0 || y < 0 || x >= width || y >= height)) {
					continue;
				}
				//
				data[c] = qrImage_cut.at<uchar>(y, x);;

			}
		}
	}

	return;

}








void IDTool_QrCode::paintQRCode_translate(cv::Mat& qrImage, std::string text, int scale, cv::Point lefttopoffset) {
	//[1]创建qr图
	qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::LOW);
	int size = qr.getSize();
	cv::Mat qrImage_cut(size * scale, size * scale, CV_8UC1, cv::Scalar(255));
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			if (qr.getModule(x, y)) {
				cv::rectangle(qrImage_cut, cv::Point(x * scale, y * scale), cv::Point((x + 1) * scale - 1, (y + 1) * scale - 1), cv::Scalar(0), cv::FILLED);
			}
		}
	}
	int heightcut = qrImage_cut.rows;
	int widthcut = qrImage_cut.cols;
	//[2]贴在指定的位置上
	int height = qrImage.rows;
	int width = qrImage.cols;
	//
	for (int r = 0; r < heightcut; r++) {
		for (int c = 0; c < widthcut; c++) {
			int rnew = lefttopoffset.y + r;
			int cnew = lefttopoffset.x + c;
			if (cnew < 0 || rnew < 0 || cnew >= width || rnew >= height) {
				continue;
			}
			else {
				qrImage.at<uchar>(rnew, cnew) = qrImage_cut.at<uchar>(r, c);
			}
		}
	}
	return;

}



//int CalibtargetWidth = 297;   //单位：mm，标定板宽度
//int CalibtargetHeight = 210;  //单位：mm，标定板高度
//float pitchsize = 2;            //单位：：mm，格子宽高
//int dpi = 300;
//int qr_interval_col = 10;            //横向隔多少个格子插一个二维码
//int qr_interval_row = 10;            //纵向隔多少个格子插一个二维码
//int qr_squaresize = 2;               //每个qr码在横/纵向上占用多少个格子，必须是偶数
//int flag_startsquare = 0;             //0:黑格起步   1：白格起步
bool IDTool_QrCode::genCalibrationTarget(int CalibtargetWidth, int CalibtargetHeight, float pitchsize, int maxsquaresize,
	int qr_interval_col, int qr_interval_row, int qr_squaresize, int flag_startsquare, int& squaresize, float& dpi, cv::Mat& calibimage) {
	//
	vector<float> valueacccept = { 0.25,0.5,1.0,2.0,4.0,5.0 };
	int flag = 0;
	for (auto&element : valueacccept) {
		if (abs(element - pitchsize) < 1e-10) {
			flag = 1;
		}
	}
	if (flag == 0) {
		squaresize = 0;
		calibimage = cv::Mat(0, 0, CV_8UC1);
		dpi = 0.0;
		return false;
	}
	//
	int squarenum_col = CalibtargetWidth / pitchsize;              //横向格子数
	int squarenum_row = CalibtargetHeight / pitchsize;              //纵向格子数
	//计算dpi
	dpi = 0.0;
	squaresize = 13;
	//
	vector<float> dpis;
	vector<int> squaresizes;
	vector<float> qrbounds;
	//
	for (; squaresize <= maxsquaresize; squaresize++) {
		int flagaccept = 2540 * squaresize % int(pitchsize * 100);
		if (flagaccept == 0) {
			dpis.push_back(25.4 / (1.0*pitchsize / squaresize));
			squaresizes.push_back(squaresize);
			//
			qrbounds.push_back(qr_squaresize*squaresize % 21);
		}
	}
	if (dpis.size() == 0) {
		squaresize = 0;
		calibimage = cv::Mat(0, 0, CV_8UC1);
		dpi = 0.0;
		return false;
	}
	else {
		int index = min_element(qrbounds.begin(), qrbounds.end()) - qrbounds.begin();
		dpi = dpis[index];
		squaresize = squaresizes[index];
	}
	//
	string pitch = "P" + to_string(pitchsize).substr(0, to_string(pitchsize).find('.') + 2);
	//
	//cv::Mat calibimage(squaresize*squarenum_row, squaresize*squarenum_col, CV_8UC1, cv::Scalar(255));
	calibimage = cv::Mat(round(1.0*CalibtargetHeight / (25.4 / dpi)), round(1.0*CalibtargetWidth / (25.4 / dpi)), CV_8UC1, cv::Scalar(255));
	//[1]画黑白格
	for (int r = 0; r < squarenum_row; r++) {
		for (int c = 0; c < squarenum_col; c++) {
			if ((flag_startsquare == 0 && ((r % 2 == 0 && c % 2 == 0) || (r % 2 == 1 && c % 2 == 1))) ||
				(flag_startsquare == 1 && ((r % 2 == 1 && c % 2 == 0) || (r % 2 == 0 && c % 2 == 1)))) {
				//画黑格子
				cv::rectangle(calibimage, cv::Point(c*squaresize, r*squaresize), cv::Point((c + 1) * squaresize - 1, (r + 1) * squaresize - 1), cv::Scalar(0), cv::FILLED);
			}
		}
	}
	//[2]画二维码
	for (int r = qr_interval_row; r < squarenum_row; r += qr_interval_row) {
		for (int c = qr_interval_col; c < squarenum_col; c += qr_interval_col) {
			//周围涂白
			cv::rectangle(calibimage, cv::Point((c - qr_squaresize / 2)*squaresize, (r - qr_squaresize / 2)*squaresize), cv::Point(((c + qr_squaresize / 2 - 1) + 1) * squaresize - 1, ((r + qr_squaresize / 2 - 1) + 1) * squaresize - 1), cv::Scalar(255), cv::FILLED);
			//绘制qr码
			int scale = int(squaresize * qr_squaresize*0.9) / 21;
			int offsetqr = (qr_squaresize* squaresize - (scale * 21)) / 2;
			cv::Point2d lefttop((c - qr_squaresize / 2)*squaresize + offsetqr, (r - qr_squaresize / 2)*squaresize + offsetqr);
			//
			std::string text_ = to_string(r) + "," + to_string(c) + "," + pitch + "MM";
			paintQRCode_translate(calibimage, text_, scale, lefttop);
		}
	}
	//
	return true;
}


