#include "pch.h"
#include"FunctionBase.h"



extern "C" CoreDLL_API bool supportsAVX() {
	int info[4];
	__cpuid(info, 1);
	bool osSupport = (info[2] & (1 << 27)) != 0;
	bool cpuSupport = (info[2] & (1 << 28)) != 0;

	if (osSupport && cpuSupport) {
		uint64_t xcr = _xgetbv(_XCR_XFEATURE_ENABLED_MASK);
		return (xcr & 0x6) == 0x6;
	}
	return false;
}

//extern "C" CoreDLL_API void generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start ) {
//	if (m == 0) {
//		combinations.push_back(current);
//		return;
//	}
//
//	for (int i = start; i < n; ++i) {
//		current.push_back(i);
//		generateCombinations(n, m - 1, current, combinations, i + 1);
//		current.pop_back();
//	}
//}




//
////#define M_FILL 0   //填充模式
////#define M_INC  1   //递增模式
////extern "C" CoreDLL_API void IterativeCombos(int n, int m,std::vector<std::vector<int>>& combinations)
////{
////	int i = 0;
////	int mode = M_FILL;
////	std::vector<int> current(m);
////
////	while (i >= 0){
////		if (mode == M_FILL)	{
////			//填充模式
////			if (i == 0) {
////				current[0] = 0;
////			}
////			else {
////				current[i] = current[i - 1] + 1;
////			}
////			//
////			if (i == m - 1)	{
////				//当前焦点已经达到最大深度
////				combinations.push_back(current);
////				mode = M_INC;	//切换为增量模式	
////			}
////			else{
////				//没有达到最大深度,继续填充下级节点
////				i++;		
////			}
////		}
////		else{
////			//增量模式
////			current[i]++;	//焦点元素递增
////			if (current[i] > n - m + i) {
////				//已经超限
////				i--;
////			}
////			else{
////				//当前焦点已经达到最大深度
////				if (i == m - 1)		{
////					combinations.push_back(current);
////				}
////				else{
////					i++;		 //继续填充下级节点
////					mode = M_FILL; //切换到填充模式
////				}
////			}
////		}
////	}
////}
//
//
//
//static long double   countfactorial(double n) {
//	long double   m = 1;
//	for (int i = 1; i <= n;i++) {
//		m *= i;
//	}
//	return m;
//}
//
//
//static long double   countCombosNum(int n,int m) {
//	if (n<=0) {
//		return 0;
//	}
//	else if (m == n || m == 0) {
//		return 1;
//	}
//	else {
//		return countfactorial(n) / (countfactorial(n-m)* countfactorial(m));
//	}
//}
//
//
//
////#define M_FILL 0   //填充模式
////#define M_INC  1   //递增模式
////extern "C" CoreDLL_API void IterativeCombos(int n, int m,std::vector<std::vector<int>>& combinations)
////{
////	int i = 0;
////	int mode = M_FILL;
////	std::vector<int> current(m);
////	//
////	int combinationsnum = countCombosNum(n,  m);
////	combinations = std::vector<std::vector<int>>(combinationsnum,current );
////	int index = 0;
////	//
////	while (i >= 0) {
////		if (mode == M_FILL) {
////			//填充模式
////			if (i == 0) {
////				current[0] = 0;
////			}
////			else {
////				current[i] = current[i - 1] + 1;
////			}
////			//
////			if (i == m - 1) {
////				//当前焦点已经达到最大深度
////				combinations[index]  = current;
////				index++;
////				mode = M_INC;	//切换为增量模式	
////			}
////			else {
////				//没有达到最大深度,继续填充下级节点
////				i++;
////			}
////		}
////		else {
////			//增量模式
////			current[i]++;	//焦点元素递增
////			if (current[i] > n - m + i) {
////				//已经超限
////				i--;
////			}
////			else {
////				//当前焦点已经达到最大深度
////				if (i == m - 1) {
////					combinations[index] = current;
////					index++;
////				}
////				else {
////					i++;		 //继续填充下级节点
////					mode = M_FILL; //切换到填充模式
////				}
////			}
////		}
////	}
////}
//
//
//
//
//
//
//#define M_FILL 0   //填充模式
//#define M_INC  1   //递增模式
//extern "C" CoreDLL_API void IterativeCombos(int n, int m,std::vector<std::vector<int>>& combinations)
//{
//	int i = 0;
//	int mode = M_FILL;
//	//
//	long long int combinationsnum = countCombosNum(n,  m);
//	combinations = std::vector<std::vector<int>>(combinationsnum, std::vector<int>(m,0));
//	int index = 0;
//	//
//	while (i >= 0 && index<combinationsnum) {
//		std::vector<int>& current = combinations[index];
//		if (mode == M_FILL) {
//			//填充模式
//			if (i == 0) {
//				current[0] = 0;
//			}
//			else {
//				current[i] = current[i - 1] + 1;
//			}
//			//
//			if (i == m - 1) {
//				//当前焦点已经达到最大深度
//				index++;
//				if (index< combinationsnum) {
//					combinations[index] = combinations[index - 1];
//				}
//				//
//				mode = M_INC;	//切换为增量模式	
//			}
//			else {
//				//没有达到最大深度,继续填充下级节点
//				i++;
//			}
//		}
//		else {
//			//增量模式
//			current[i]++;	//焦点元素递增
//			if (current[i] > n - m + i) {
//				//已经超限
//				i--;
//			}
//			else {
//				//当前焦点已经达到最大深度
//				if (i == m - 1) {
//					index++;
//					if (index < combinationsnum) {
//						combinations[index] = combinations[index - 1];
//					}
//				}
//				else {
//					i++;		 //继续填充下级节点
//					mode = M_FILL; //切换到填充模式
//				}
//			}
//		}
//	}
//}







extern "C" CoreDLL_API double CountMax(vector<double> vec) {
	if (vec.size() == 0) {
		return -1;
	}
	double max = vec[0];
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] > max) {
			max = vec[i];
		}
	}
	return max;
}



extern "C" CoreDLL_API double CountMin(vector<double> vec) {
	if (vec.size() == 0) {
		return -1;
	}
	double min = vec[0];
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] < min) {
			min = vec[i];
		}
	}
	return min;
}



extern "C" CoreDLL_API int FindMaxIndex_i(vector<int> Tuple) {
	vector<int>::iterator itMax = max_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMax);
}


extern "C" CoreDLL_API int FindMaxIndex_d(vector<double> Tuple) {
	vector<double>::iterator itMax = max_element(Tuple.begin(), Tuple.end());
	return distance(Tuple.begin(), itMax);
}








//【1】绘制线段
extern "C" CoreDLL_API bool DrawSegmentIns_gray(cv::Mat& Image, InsLineSegment line, int Gray) {
	if (Image.channels() != 1) {
		return false;
	}
	cv::line(Image, line.start, line.end, std::max(std::min(Gray, 255), 0), 1, 8);
	return true;
}




extern "C" CoreDLL_API bool DrawSegmentIns_color(cv::Mat& Image, InsLineSegment line, cv::Scalar color) {
	if (Image.channels() != 3) {
		return false;
	}
	cv::line(Image, line.start, line.end, color, 1, 8);
	return true;
}



//【2】绘制直线
/**
 * 求二元一次方程的系数
 * y1 = k * x1 + b => k = (y1 - b) / x1
 * y2 = k * x2 + b => y2 = ((y1 - b) / x1) * x2 + b
 */
vector<double> binaryEquationGetKB(double x1, double y1, double x2, double y2) {
	double k = (y1 - y2) / (x1 - x2);
	double b = (x1 * y2 - x2 * y1) / (x1 - x2);
	return{ k,b };
}



extern "C" CoreDLL_API bool DrawLineIns_gray(cv::Mat& Image, InsLine line, int Gray) {
	if (Image.channels() != 1) {
		return false;
	}
	//
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) != 0 &&
		abs((line.start.y - end.y) / (line.start.x - end.x)) < 10000) {
		//普通直线
		vector<double> kbArr = binaryEquationGetKB(line.start.x, line.start.y, end.x, end.y);
		double k = kbArr[0];
		double b = kbArr[1];
		//
		cv::line(Image, cv::Point(0, b), cv::Point(Image.cols, Image.cols*k + b), std::max(std::min(Gray, 255), 0), 1, 8);
	}
	else {
		cv::line(Image, cv::Point(line.start.x, 0), cv::Point(line.start.x, Image.rows), std::max(std::min(Gray, 255), 0), 1, 8);
	}
	//
	return true;
}



extern "C" CoreDLL_API bool DrawLineIns_color(cv::Mat& Image, InsLine line, cv::Scalar color) {
	if (Image.channels() != 3) {
		return false;
	}
	//
	cv::Point2d end = line.getEnd();
	if (abs(line.start.x - end.x) != 0 &&
		abs((line.start.y - end.y) / (line.start.x - end.x)) < 10000) {
		//普通直线
		vector<double> kbArr = binaryEquationGetKB(line.start.x, line.start.y, end.x, end.y);
		double k = kbArr[0];
		double b = kbArr[1];
		//
		cv::line(Image, cv::Point(0, b), cv::Point(Image.cols, Image.cols*k + b), color, 1, 8);
	}
	else {
		cv::line(Image, cv::Point(line.start.x, 0), cv::Point(line.start.x, Image.rows), color, 1, 8);
	}
	return true;
}


extern "C" CoreDLL_API bool DrawLineIns_color_thick(cv::Mat& Image, InsLine line, cv::Scalar color, int thickness) {
	if (Image.channels() != 3) {
		return false;
	}

	cv::Point2d end = line.getEnd();
	double dx = end.x - line.start.x;
	double dy = end.y - line.start.y;

	// 判断是否是接近垂直的直线
	if (std::abs(dx) > 1e-6) {  // 避免 dx 过小导致计算溢出
		double k = dy / dx;
		double b = line.start.y - k * line.start.x;

		// 计算线的起点和终点
		cv::Point2d pt1(0, b);
		cv::Point2d pt2(Image.cols - 1, k * (Image.cols - 1) + b);

		// 限制范围，确保 pt1 和 pt2 在图像内
		if (pt1.y < 0) {
			pt1.x = -b / k;
			pt1.y = 0;
		}
		else if (pt1.y > Image.rows - 1) {
			pt1.x = (Image.rows - 1 - b) / k;
			pt1.y = Image.rows - 1;
		}
		if (pt2.y < 0) {
			pt2.x = -b / k;
			pt2.y = 0;
		}
		else if (pt2.y > Image.rows - 1) {
			pt2.x = (Image.rows - 1 - b) / k;
			pt2.y = Image.rows - 1;
		}

		cv::line(Image, pt1, pt2, color, thickness, cv::LINE_AA);
	}
	else {
		// 垂直线
		cv::line(Image, cv::Point(line.start.x, 0), cv::Point(line.start.x, Image.rows - 1), color, thickness, cv::LINE_AA);
	}

	return true;
}




//【2】绘制圆
extern "C" CoreDLL_API bool DrawCircleIns_gray(cv::Mat& Image, InsCircle circle, int gray)
{
	if (Image.channels() != 1) {
		return false;
	}
	cv::circle(Image, circle.center, circle.radius, gray, 1, 8);
	return true;
}




extern "C" CoreDLL_API bool DrawCircleIns_color(cv::Mat& Image, InsCircle circle, cv::Scalar color)
{
	if (Image.channels() != 3) {
		return false;
	}
	cv::circle(Image, circle.center, circle.radius, color, 1, 8);
	return true;
}




//【3】绘制椭圆
extern "C" CoreDLL_API bool DrawEllipseIns_gray(cv::Mat& Image, InsEllipse ellipse, int gray) {
	if (Image.channels() != 1) {
		return false;
	}
	cv::ellipse(Image, byRectangleAffinedIns(ellipse.rectangle), gray, 1, 8);
	return true;
}





extern "C" CoreDLL_API bool DrawEllipseIns_color(cv::Mat& Image, InsEllipse ellipse, cv::Scalar color) {
	if (Image.channels() != 3) {
		return false;
	}
	cv::ellipse(Image, byRectangleAffinedIns(ellipse.rectangle), color, 1, 8);
	return true;
}






extern "C" CoreDLL_API cv::RotatedRect byRectangleAffinedIns(InsRectangleAffine rectaffine) {
	return cv::RotatedRect(rectaffine.center, cv::Size2f(rectaffine.width, rectaffine.height), RAD2DEG(rectaffine.angle));
}




extern "C" CoreDLL_API InsRectangleAffine byCVRotatedRect(cv::RotatedRect rectrotate) {
	return InsRectangleAffine(rectrotate.center, rectrotate.size.width, rectrotate.size.height, DEG2RAD(rectrotate.angle));
}






//【7】绘制cross
extern "C" CoreDLL_API void DrawCross(cv::Mat& inputMat, cv::Point2d p, double dAngle, double dSize, cv::Scalar color, int nThickness)
{
	if (inputMat.empty())
	{
		return;
	}
	InsRectangleAffine rotateRect(p, cv::Size2d(dSize, dSize), dAngle);
	//Point2f rectPoints[4];
	//rotateRect.vpdEquinoxPoints(rectPoints);
	vector<cv::Point2f>rectPoints = points_RotatedRect(byRectangleAffinedIns(rotateRect));
	line(inputMat, rectPoints[0], rectPoints[2], color, nThickness, 8);
	line(inputMat, rectPoints[1], rectPoints[3], color, nThickness, 8);
}





extern "C" CoreDLL_API void DrawCrosses(cv::Mat& image, vector<cv::Point2d> centers, double dAngle, double dSize, cv::Scalar color, int nThickness) {
	for (int i = 0; i < centers.size(); i++) {
		DrawCross(image, centers[i], dAngle, dSize, color, nThickness);
	}
	return;
}






//【8】绘制旋转矩形
extern "C" CoreDLL_API void DrawRectangle_gray(cv::Mat& inputMat, cv::RotatedRect rRect, int color, int nThickness)
{
	vector<cv::Point2f>pfRectPoints = points_RotatedRect(rRect);
	for (int i = 0; i < 4; i++)
	{
		line(inputMat, pfRectPoints[i], pfRectPoints[(i + 1) % 4], color, nThickness, 16);
	}
}


extern "C" CoreDLL_API void DrawRectangle_color(cv::Mat& inputMat, cv::RotatedRect rRect, cv::Scalar color, int nThickness)
{
	vector<cv::Point2f>pfRectPoints = points_RotatedRect(rRect);
	for (int i = 0; i < 4; i++)
	{
		line(inputMat, pfRectPoints[i], pfRectPoints[(i + 1) % 4], color, nThickness, 16);
	}
}



//【9】根据左上、右下、angle计算RotatedRect
//传入弧度
extern "C" CoreDLL_API cv::RotatedRect getRotatedrect(cv::Point Plt, cv::Point Pbr, double angle) {
	double k = atan(double(Pbr.y - Plt.y) / (Pbr.x - Plt.x));
	double angler = -PI + k + angle;
	cv::RotatedRect rotatedrect;
	cv::Point center = (Plt + Pbr) / 2;
	double R2 = (Plt.x - Pbr.x)*(Plt.x - Pbr.x) + (Plt.y - Pbr.y)*(Plt.y - Pbr.y);
	double width = sqrt(R2 / (1 + tan(angler)*tan(angler)));
	double height = width * tan(angler);
	return cv::RotatedRect(center, cv::Size(width, height), RAD2DEG(-angle));

}


extern "C" CoreDLL_API InsRectangleAffine getRectangleAffinedIns(cv::Point Plt, cv::Point Pbr, double angle) {
	double k = atan(double(Pbr.y - Plt.y) / (Pbr.x - Plt.x));
	double angler = -PI + k + angle;
	InsRectangleAffine rotatedrect;
	cv::Point center = (Plt + Pbr) / 2;
	double R2 = (Plt.x - Pbr.x)*(Plt.x - Pbr.x) + (Plt.y - Pbr.y)*(Plt.y - Pbr.y);
	double width = sqrt(R2 / (1 + tan(angler)*tan(angler)));
	double height = width * tan(angler);
	return InsRectangleAffine(center, cv::Size(width, height), -angle);

}





//【10】计算RotatedRect四点坐标
extern "C" CoreDLL_API std::vector<cv::Point2f> points_RotatedRect(cv::RotatedRect rect) {
	std::vector<cv::Point2f> Points(4);
	//
	double _angle = rect.angle * CV_PI / 180.;   //cv::RotatedRect的angle为角度，此处强转为rad
	float b = (float)cos(_angle)*0.5f;
	float a = (float)sin(_angle)*0.5f;
	Points[0].x = rect.center.x - a * rect.size.height - b * rect.size.width;
	Points[0].y = rect.center.y + b * rect.size.height - a * rect.size.width;
	Points[1].x = rect.center.x + a * rect.size.height - b * rect.size.width;
	Points[1].y = rect.center.y - b * rect.size.height - a * rect.size.width;
	Points[2].x = 2 * rect.center.x - Points[0].x;
	Points[2].y = 2 * rect.center.y - Points[0].y;
	Points[3].x = 2 * rect.center.x - Points[1].x;
	Points[3].y = 2 * rect.center.y - Points[1].y;
	//
	return Points;
}


extern "C" CoreDLL_API std::vector<cv::Point2f> points_RotatedRect_3(cv::RotatedRect rect) {
	std::vector<cv::Point2f> Points(3);
	//
	double _angle = rect.angle * CV_PI / 180.;   //cv::RotatedRect的angle为角度，此处强转为rad
	float b = (float)cos(_angle)*0.5f;
	float a = (float)sin(_angle)*0.5f;
	Points[0].x = rect.center.x - a * rect.size.height - b * rect.size.width;
	Points[0].y = rect.center.y + b * rect.size.height - a * rect.size.width;
	Points[1].x = rect.center.x + a * rect.size.height - b * rect.size.width;
	Points[1].y = rect.center.y - b * rect.size.height - a * rect.size.width;
	Points[2].x = 2 * rect.center.x - Points[0].x;
	Points[2].y = 2 * rect.center.y - Points[0].y;
	//
	return Points;
}



extern "C" CoreDLL_API std::vector<cv::Point2f> points_InsRectangleAffine(InsRectangleAffine rect) {
	std::vector<cv::Point2f> Points(4);
	//
	double _angle = rect.angle;   //cv::RotatedRect的angle为角度，此处强转为rad
	float b = (float)cos(_angle)*0.5f;
	float a = (float)sin(_angle)*0.5f;
	Points[0].x = rect.center.x - a * rect.size.height - b * rect.size.width;
	Points[0].y = rect.center.y + b * rect.size.height - a * rect.size.width;
	Points[1].x = rect.center.x + a * rect.size.height - b * rect.size.width;
	Points[1].y = rect.center.y - b * rect.size.height - a * rect.size.width;
	Points[2].x = 2 * rect.center.x - Points[0].x;
	Points[2].y = 2 * rect.center.y - Points[0].y;
	Points[3].x = 2 * rect.center.x - Points[1].x;
	Points[3].y = 2 * rect.center.y - Points[1].y;
	//
	return Points;
}





extern "C" CoreDLL_API bool intersection_polygon(vector<cv::Point> c1, vector<cv::Point> c2, vector<vector<cv::Point>> &contoursintersection) {
	contoursintersection.clear();
	//
	Clipper intersectionworker;
	ClipperLib::Path p1, p2;
	ClipperLib::Paths solution;
	transform_contour_to_path(c1, p1, true);
	transform_contour_to_path(c2, p2, true);
	intersectionworker.AddPath(p1, ClipperLib::ptSubject, true);
	intersectionworker.AddPath(p2, ClipperLib::ptClip, true);
	intersectionworker.Execute(ClipperLib::ctIntersection, solution, pftEvenOdd, pftEvenOdd);
	transform_paths_to_points(solution, contoursintersection, true);
	return true;
}




extern "C" CoreDLL_API bool intersection_polygond(vector<cv::Point2f> c1, vector<cv::Point2f> c2, vector<vector<cv::Point>> &contoursintersection) {
	contoursintersection.clear();
	//
	Clipper intersectionworker;
	ClipperLib::Path p1, p2;
	ClipperLib::Paths solution;
	transform_contour_to_path_d(c1, p1, true);
	transform_contour_to_path_d(c2, p2, true);
	intersectionworker.AddPath(p1, ClipperLib::ptSubject, true);
	intersectionworker.AddPath(p2, ClipperLib::ptClip, true);
	intersectionworker.Execute(ClipperLib::ctIntersection, solution, pftEvenOdd, pftEvenOdd);
	transform_paths_to_points(solution, contoursintersection, true);
	return true;
}




extern "C" CoreDLL_API  cv::Mat transMyImagetoMat(ccInsImage myimage) {
	cv::Mat m;
	if (myimage.channels == 1) {
		if (myimage.stride / myimage.width >= 2) {
			m = cv::Mat(myimage.height, myimage.width, CV_16UC1, myimage.data, myimage.stride);
		}
		else {
			m = cv::Mat(myimage.height, myimage.width, CV_8UC1, myimage.data, myimage.stride);
		}
	}
	else if (myimage.channels == 3) {
		m = cv::Mat(myimage.height, myimage.width, CV_8UC3, myimage.data, myimage.stride);
	}
	else {
		m = cv::Mat(myimage.height, myimage.width, CV_8UC1);

	}
	return m;
}

extern "C" CoreDLL_API   ccInsImage transMattoMyImage(cv::Mat& matimage) {
	ccInsImage myimage;
	myimage.data = matimage.data;
	myimage.channels = matimage.channels();
	myimage.width = matimage.cols;
	myimage.height = matimage.rows;
	myimage.stride = matimage.step;
	//
	return myimage;
}


extern "C" CoreDLL_API   void GetSegmentPoints(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end) {
	double dx = end.x - start.x;
	double dy = end.y - start.y;
	double steps = std::max(std::abs(dx), std::abs(dy));

	double xIncrement = dx / steps;
	double yIncrement = dy / steps;

	for (double t = 0.0; t <= steps; t += 1.0) {
		double x = start.x + t * xIncrement;
		double y = start.y + t * yIncrement;
		linePixels.emplace_back(x, y);
	}
}


extern "C" CoreDLL_API   void GetSegmentPoints_offset(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end,int offsetx,int offsety) {
	float dx, dy, steps, xIncrement,yIncrement;
	//
	dx = end.x - start.x;
	dy = end.y - start.y;
	steps = std::max(std::abs(dx), std::abs(dy));
	if (steps < 1e-5) {
		float starty = start.y + offsety;
		float endy = end.y + offsety;
		float xx = start.x + offsetx;
		for (float t = starty; t <= endy; t += 1.0) {
			linePixels.emplace_back(xx, t);
		}
	}
	else {
		xIncrement = dx / steps;
		yIncrement = dy / steps;

		float startx = start.x + offsetx;
		float starty = start.y + offsety;

		for (float t = 0.0; t <= steps; t += 1.0) {
			linePixels.emplace_back(startx, starty);
			startx += xIncrement;
			starty += yIncrement;
		}
	}
}



////稳定版本
extern "C" CoreDLL_API   void GetSegmentPoints_offset_frontback(std::vector<cv::Point>& linePixels, std::vector<cv::Point>& linePixels_frontback, const cv::Point2f& start, const cv::Point2f& end, int offsetx, int offsety) {
	float dx, dy, steps, xIncrement, yIncrement;


	dx = end.x - start.x;
	dy = end.y - start.y;
	steps = std::max(std::abs(dx), std::abs(dy));
	if (steps < 1e-5) {
		float starty = start.y + offsety;
		float endy = end.y + offsety;
		for (float t = starty; t <= endy; t += 1.0) {
			linePixels.emplace_back(start.x + offsetx, t);
		}
		//
		linePixels_frontback.emplace_back(start.x + offsetx, starty);
		linePixels_frontback.push_back(linePixels.back());
	}
	else {
		xIncrement = dx / steps;
		yIncrement = dy / steps;

		float startx = start.x + offsetx;
		float starty = start.y + offsety;

		linePixels_frontback.emplace_back(startx, starty);

		for (float t = 0.0; t <= steps; t += 1.0) {
			startx += 1.0* xIncrement;
			starty += 1.0* yIncrement;
			linePixels.emplace_back(startx, starty);
		}
		//
		linePixels_frontback.push_back(linePixels.back());
	}
}



extern "C" CoreDLL_API   void GetSegmentPoints_offset_frontback_morepoints(std::vector<cv::Point>& linePixels, std::vector<cv::Point>& linePixels_frontback, const cv::Point2f& start, const cv::Point2f& end, int offsetx, int offsety) {
	float dx, dy, steps, xIncrement, yIncrement;


	dx = end.x - start.x;
	dy = end.y - start.y;
	steps = std::max(std::abs(dx), std::abs(dy));
	if (std::abs(dx) < 1e-5) {
		float starty = start.y + offsety;
		float endy = end.y + offsety;
		for (float t = starty; t <= endy; t += 1.0) {
			linePixels.emplace_back(start.x + offsetx, t);
		}
		//
		linePixels_frontback.emplace_back(start.x + offsetx, starty);
		linePixels_frontback.emplace_back(start.x + offsetx, endy);
	}
	else if (std::abs(dy) < 1e-5) {
		float startx = start.x + offsetx;
		float endx = end.x + offsetx;
		for (float t = startx; t <= endx; t += 1.0) {
			linePixels.emplace_back(t, start.y + offsety);
		}
		//
		linePixels_frontback.emplace_back(startx, start.y + offsety);
		linePixels_frontback.emplace_back(endx, start.y + offsety);
	}
	else {
		xIncrement = dx / steps;
		yIncrement = dy / steps;

		float startx = start.x + offsetx;
		float starty = start.y + offsety;

		int xnow = startx, ynow = starty;
		int xlast, ylast;

		linePixels_frontback.emplace_back(startx, starty);
		linePixels.emplace_back(startx, starty);
		for (float t = 1.0; t <= steps; t += 1.0) {
			xlast = xnow;
			ylast = ynow;

			xnow = floor(startx + t * xIncrement);
			ynow = floor(starty + t * yIncrement);

			linePixels.emplace_back(xnow, ynow);
			if (abs(xnow - xlast) > 0 || abs(ynow - ylast) > 0) {
				linePixels_frontback.emplace_back(xnow, ynow);
			}
		}
		//
		linePixels_frontback.emplace_back(linePixels.back());
	}
}





static const float SinTable[] =
{ 0.0000000f, 0.0174524f, 0.0348995f, 0.0523360f, 0.0697565f, 0.0871557f,
0.1045285f, 0.1218693f, 0.1391731f, 0.1564345f, 0.1736482f, 0.1908090f,
0.2079117f, 0.2249511f, 0.2419219f, 0.2588190f, 0.2756374f, 0.2923717f,
0.3090170f, 0.3255682f, 0.3420201f, 0.3583679f, 0.3746066f, 0.3907311f,
0.4067366f, 0.4226183f, 0.4383711f, 0.4539905f, 0.4694716f, 0.4848096f,
0.5000000f, 0.5150381f, 0.5299193f, 0.5446390f, 0.5591929f, 0.5735764f,
0.5877853f, 0.6018150f, 0.6156615f, 0.6293204f, 0.6427876f, 0.6560590f,
0.6691306f, 0.6819984f, 0.6946584f, 0.7071068f, 0.7193398f, 0.7313537f,
0.7431448f, 0.7547096f, 0.7660444f, 0.7771460f, 0.7880108f, 0.7986355f,
0.8090170f, 0.8191520f, 0.8290376f, 0.8386706f, 0.8480481f, 0.8571673f,
0.8660254f, 0.8746197f, 0.8829476f, 0.8910065f, 0.8987940f, 0.9063078f,
0.9135455f, 0.9205049f, 0.9271839f, 0.9335804f, 0.9396926f, 0.9455186f,
0.9510565f, 0.9563048f, 0.9612617f, 0.9659258f, 0.9702957f, 0.9743701f,
0.9781476f, 0.9816272f, 0.9848078f, 0.9876883f, 0.9902681f, 0.9925462f,
0.9945219f, 0.9961947f, 0.9975641f, 0.9986295f, 0.9993908f, 0.9998477f,
1.0000000f, 0.9998477f, 0.9993908f, 0.9986295f, 0.9975641f, 0.9961947f,
0.9945219f, 0.9925462f, 0.9902681f, 0.9876883f, 0.9848078f, 0.9816272f,
0.9781476f, 0.9743701f, 0.9702957f, 0.9659258f, 0.9612617f, 0.9563048f,
0.9510565f, 0.9455186f, 0.9396926f, 0.9335804f, 0.9271839f, 0.9205049f,
0.9135455f, 0.9063078f, 0.8987940f, 0.8910065f, 0.8829476f, 0.8746197f,
0.8660254f, 0.8571673f, 0.8480481f, 0.8386706f, 0.8290376f, 0.8191520f,
0.8090170f, 0.7986355f, 0.7880108f, 0.7771460f, 0.7660444f, 0.7547096f,
0.7431448f, 0.7313537f, 0.7193398f, 0.7071068f, 0.6946584f, 0.6819984f,
0.6691306f, 0.6560590f, 0.6427876f, 0.6293204f, 0.6156615f, 0.6018150f,
0.5877853f, 0.5735764f, 0.5591929f, 0.5446390f, 0.5299193f, 0.5150381f,
0.5000000f, 0.4848096f, 0.4694716f, 0.4539905f, 0.4383711f, 0.4226183f,
0.4067366f, 0.3907311f, 0.3746066f, 0.3583679f, 0.3420201f, 0.3255682f,
0.3090170f, 0.2923717f, 0.2756374f, 0.2588190f, 0.2419219f, 0.2249511f,
0.2079117f, 0.1908090f, 0.1736482f, 0.1564345f, 0.1391731f, 0.1218693f,
0.1045285f, 0.0871557f, 0.0697565f, 0.0523360f, 0.0348995f, 0.0174524f,
0.0000000f, -0.0174524f, -0.0348995f, -0.0523360f, -0.0697565f, -0.0871557f,
-0.1045285f, -0.1218693f, -0.1391731f, -0.1564345f, -0.1736482f, -0.1908090f,
-0.2079117f, -0.2249511f, -0.2419219f, -0.2588190f, -0.2756374f, -0.2923717f,
-0.3090170f, -0.3255682f, -0.3420201f, -0.3583679f, -0.3746066f, -0.3907311f,
-0.4067366f, -0.4226183f, -0.4383711f, -0.4539905f, -0.4694716f, -0.4848096f,
-0.5000000f, -0.5150381f, -0.5299193f, -0.5446390f, -0.5591929f, -0.5735764f,
-0.5877853f, -0.6018150f, -0.6156615f, -0.6293204f, -0.6427876f, -0.6560590f,
-0.6691306f, -0.6819984f, -0.6946584f, -0.7071068f, -0.7193398f, -0.7313537f,
-0.7431448f, -0.7547096f, -0.7660444f, -0.7771460f, -0.7880108f, -0.7986355f,
-0.8090170f, -0.8191520f, -0.8290376f, -0.8386706f, -0.8480481f, -0.8571673f,
-0.8660254f, -0.8746197f, -0.8829476f, -0.8910065f, -0.8987940f, -0.9063078f,
-0.9135455f, -0.9205049f, -0.9271839f, -0.9335804f, -0.9396926f, -0.9455186f,
-0.9510565f, -0.9563048f, -0.9612617f, -0.9659258f, -0.9702957f, -0.9743701f,
-0.9781476f, -0.9816272f, -0.9848078f, -0.9876883f, -0.9902681f, -0.9925462f,
-0.9945219f, -0.9961947f, -0.9975641f, -0.9986295f, -0.9993908f, -0.9998477f,
-1.0000000f, -0.9998477f, -0.9993908f, -0.9986295f, -0.9975641f, -0.9961947f,
-0.9945219f, -0.9925462f, -0.9902681f, -0.9876883f, -0.9848078f, -0.9816272f,
-0.9781476f, -0.9743701f, -0.9702957f, -0.9659258f, -0.9612617f, -0.9563048f,
-0.9510565f, -0.9455186f, -0.9396926f, -0.9335804f, -0.9271839f, -0.9205049f,
-0.9135455f, -0.9063078f, -0.8987940f, -0.8910065f, -0.8829476f, -0.8746197f,
-0.8660254f, -0.8571673f, -0.8480481f, -0.8386706f, -0.8290376f, -0.8191520f,
-0.8090170f, -0.7986355f, -0.7880108f, -0.7771460f, -0.7660444f, -0.7547096f,
-0.7431448f, -0.7313537f, -0.7193398f, -0.7071068f, -0.6946584f, -0.6819984f,
-0.6691306f, -0.6560590f, -0.6427876f, -0.6293204f, -0.6156615f, -0.6018150f,
-0.5877853f, -0.5735764f, -0.5591929f, -0.5446390f, -0.5299193f, -0.5150381f,
-0.5000000f, -0.4848096f, -0.4694716f, -0.4539905f, -0.4383711f, -0.4226183f,
-0.4067366f, -0.3907311f, -0.3746066f, -0.3583679f, -0.3420201f, -0.3255682f,
-0.3090170f, -0.2923717f, -0.2756374f, -0.2588190f, -0.2419219f, -0.2249511f,
-0.2079117f, -0.1908090f, -0.1736482f, -0.1564345f, -0.1391731f, -0.1218693f,
-0.1045285f, -0.0871557f, -0.0697565f, -0.0523360f, -0.0348995f, -0.0174524f,
-0.0000000f, 0.0174524f, 0.0348995f, 0.0523360f, 0.0697565f, 0.0871557f,
0.1045285f, 0.1218693f, 0.1391731f, 0.1564345f, 0.1736482f, 0.1908090f,
0.2079117f, 0.2249511f, 0.2419219f, 0.2588190f, 0.2756374f, 0.2923717f,
0.3090170f, 0.3255682f, 0.3420201f, 0.3583679f, 0.3746066f, 0.3907311f,
0.4067366f, 0.4226183f, 0.4383711f, 0.4539905f, 0.4694716f, 0.4848096f,
0.5000000f, 0.5150381f, 0.5299193f, 0.5446390f, 0.5591929f, 0.5735764f,
0.5877853f, 0.6018150f, 0.6156615f, 0.6293204f, 0.6427876f, 0.6560590f,
0.6691306f, 0.6819984f, 0.6946584f, 0.7071068f, 0.7193398f, 0.7313537f,
0.7431448f, 0.7547096f, 0.7660444f, 0.7771460f, 0.7880108f, 0.7986355f,
0.8090170f, 0.8191520f, 0.8290376f, 0.8386706f, 0.8480481f, 0.8571673f,
0.8660254f, 0.8746197f, 0.8829476f, 0.8910065f, 0.8987940f, 0.9063078f,
0.9135455f, 0.9205049f, 0.9271839f, 0.9335804f, 0.9396926f, 0.9455186f,
0.9510565f, 0.9563048f, 0.9612617f, 0.9659258f, 0.9702957f, 0.9743701f,
0.9781476f, 0.9816272f, 0.9848078f, 0.9876883f, 0.9902681f, 0.9925462f,
0.9945219f, 0.9961947f, 0.9975641f, 0.9986295f, 0.9993908f, 0.9998477f,
1.0000000f
};



static void sincos(int angle, float& cosval, float& sinval)
{
	angle += (angle < 0 ? 360 : 0);
	sinval = SinTable[angle];
	cosval = SinTable[450 - angle];
}

extern "C" CoreDLL_API   void ellipse2Poly_ins(cv::Point2d center, cv::Size2d axes, double angle,int arc_start, int arc_end,double delta, std::vector<cv::Point2f>& pts)
{
	float alpha, beta;
	float i;

	while (angle < 0)
		angle += 360;
	while (angle > 360)
		angle -= 360;

	if (arc_start > arc_end)
	{
		i = arc_start;
		arc_start = arc_end;
		arc_end = i;
	}
	while (arc_start < 0)
	{
		arc_start += 360;
		arc_end += 360;
	}
	while (arc_end > 360)
	{
		arc_end -= 360;
		arc_start -= 360;
	}
	if (arc_end - arc_start > 360)
	{
		arc_start = 0;
		arc_end = 360;
	}

	angle += (angle < 0 ? 360 : 0);
	beta = sin(DEG2RAD(angle));
	alpha = sin(DEG2RAD(450 - angle));
	//sincos(angle, alpha, beta);
	pts.resize(0);

	for (i = arc_start; i < arc_end + delta; i += delta)
	{
		double x, y;
		angle = i;
		if (angle > arc_end)
			angle = arc_end;
		if (angle < 0)
			angle += 360;
		//
		x = axes.width * sin(DEG2RAD(450 - angle));
		y = axes.height * sin(DEG2RAD(angle));
		//x = axes.width * SinTable[450 - angle];
		//y = axes.height * SinTable[angle];
		//
		pts.emplace_back(center.x + x * alpha - y * beta, center.y + x * beta + y * alpha);
	}

	// If there are no points, it's a zero-size polygon
	if (pts.size() == 1) {
		pts.assign(2, center);
	}
}







