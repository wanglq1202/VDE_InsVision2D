#include"pch.h"
#include"InsDetectMEThole.h"
#include<numeric>
#include <unordered_map>


struct pair_hash {
	std::size_t operator()(const std::pair<int, int>& p) const noexcept {
		return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
	}
};

double distancepointpoint_pow(cv::Point2d start, cv::Point2d end) {
	return (start.y - end.y)*(start.y - end.y) + (start.x - end.x)*(start.x - end.x);
}


void DrawCrosses_i(cv::Mat& image, vector<cv::Point> centers, double dAngle, double dSize, cv::Scalar color, int nThickness) {
	for (int i = 0; i < centers.size(); i++) {
		DrawCross(image, centers[i], dAngle, dSize, color, nThickness);
	}
	return;
}





//blob+网格定位+拟合圆



void seletshapeproto(vector<Region>& regions, cv::Mat& imagepattern, vector<Region>& regionresult) {
	regionresult.clear();
	for (int ind = 0; ind < regions.size(); ind++) {
		auto region = regions[ind];
		int Ifdrawed = 0;
		for (int r = region.rowstart; r <= region.rowend; r++) {
			uchar* imagepatterndata = imagepattern.ptr<uchar>(r);
			for (int cinfor = 0; cinfor < region.col_informations[r - region.rowstart].size(); cinfor += 2) {
				for (int c = region.col_informations[r - region.rowstart][cinfor]; c <= region.col_informations[r - region.rowstart][cinfor + 1]; c++) {
					if (imagepatterndata[c] > 0) {
						//绘制当前region并跳出开始处理下个region
						regionresult.push_back( region);
						//
						Ifdrawed = 1;
						break;
					}
				}
				if (Ifdrawed == 1) {
					break;
				}
			}
			if (Ifdrawed == 1) {
				break;
			}
		}
	}
	return;
}



// 函数：获取从小到大排序的索引号
std::vector<int> getSortedIndices(const std::vector<double>& vec) {
	// 创建一个索引数组，初始化为 0 到 n-1
	std::vector<int> indices(vec.size());
	std::iota(indices.begin(), indices.end(), 0);

	// 自定义排序：根据 vec 中的值对 indices 排序
	std::sort(indices.begin(), indices.end(),
		[&vec](int a, int b) { return vec[a] < vec[b]; });

	return indices;
}

bool countimageboundingboxes(vector<Region>& connections, vector<cv::Rect>& Rectangle1s) {
	Rectangle1s.clear();
	int xmin, xmax;
	for (int i = 0; i < connections.size(); i++) {
		xmin = connections[i].col_informations[0].front();
		xmax = connections[i].col_informations[0].back();
		for (const vector<int>& element : connections[i].col_informations) {
			if (element.front() < xmin) {
				xmin = element.front();
			}
			if (element.back() > xmax) {
				xmax = element.back();
			}
		}
		//
		Rectangle1s.emplace_back(xmin, connections[i].rowstart, xmax - xmin + 1, connections[i].rowend - connections[i].rowstart + 1);
	}
	return true;
}





//bool InsDetectMETHole::Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh, int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
//	vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
//	vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
//	vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
//	vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
//	vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
//	vector<InsLine>& lines,
//	int Ifcountfitcircle, vector<InsCircle>& fitcircles,
//	int Ifcountoutercircle, vector<InsCircle>& outercircles,
//	int Ifcountinnercircle, vector<InsCircle>& innercircles,
//	int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
//	int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
//)
//{
//	//【0】
//	int height = inputimage.rows;
//	int width = inputimage.cols;
//	//
//	contoursselect.clear();
//	Labelsofcontours.clear();
//	RightCenters.clear();
//	RightCenters_labels.clear();
//	RightCentersIndex.clear();
//	LossCenters.clear();
//	LossCenters_labels.clear();
//	WrongCenters.clear();
//	WrongCentersIndex.clear();
//	StandardCenters.clear();
//	StandardCenters_labels.clear();
//	lines.clear();
//	fitcircles.clear();
//	outercircles.clear();
//	innercircles.clear();
//
//	double start = static_cast<double>(cv::getTickCount());
//
//
//	//【1】预处理,分割孔
//	//[1]低阈值提取（认为一定要存在这么低的灰度附近才可能存在孔）
//	cv::Mat imagethresh;
//	cv::threshold(inputimage, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);
//	std::vector<Region> connectionsimagethresh;
//	insgetcontoursobject.GetConnections_FromBinaryImage(imagethresh, connectionsimagethresh, 0, 0, -1);
//	//
//	time01 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[2]低阈值区附近膨胀一大圈抠图
//	cv::Mat imagethreshdilate;
//	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(radiusreference / 2, radiusreference / 2));
//	cv::dilate(imagethresh, imagethreshdilate, kernel);
//	//
//	time02 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	cv::Mat imagetest = inputimage.clone();
//	for (int r = 0; r < height; r++) {
//		uchar* imagethreshdilatedata = imagethreshdilate.ptr<uchar>(r);
//		uchar* imagetestdata = imagetest.ptr<uchar>(r);
//		for (int c = 0; c < width; c++) {
//			if (imagethreshdilatedata[c] == 0) {
//				imagetestdata[c] = 255;
//			}
//		}
//	}
//	//
//	time03 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[3]高阈值提取（在一定有孔区周围提孔的形状）
//	cv::threshold(imagetest, imagethreshdilate, binarythreshhigh, 255, cv::THRESH_BINARY_INV);
//	vector<Region>connectionsimagethresh_;
//	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethresh_, 0, 0, -1);	//经过面积筛选的region
//	seletshapeproto(connectionsimagethresh_, imagethresh, connectionsimagethresh);
//	//
//	time04 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[4]开始union操作，孔区就近合并
//	//孔区域膨胀unionsize
//	kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
//	cv::dilate(imagethreshdilate, imagethreshdilate, kernel);
//	TM_ClearComponentLessThanSpecificSize(imagethreshdilate.data, imagethreshdilate.data, imagethreshdilate.cols,
//		imagethreshdilate.rows, imagethreshdilate.step, areathresh);
//	//
//	time05 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//膨胀图提region
//	std::vector<Region> connectionsimagethreshdilate;
//	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
//	//
//	time06 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//每个膨胀region找到和它有交集的所有孔区，合并为一个孔
//	vector<cv::Rect> Rectangle1s_connectionsimagethreshdilate;
//	countimageboundingboxes(connectionsimagethreshdilate, Rectangle1s_connectionsimagethreshdilate);
//	vector<cv::Rect> Rectangle1s_connectionsimagethresh;
//	countimageboundingboxes(connectionsimagethresh, Rectangle1s_connectionsimagethresh);
//	//
//	time07 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	vector<vector<cv::Point>> contoursselect_temp;
//	for (int a = 0; a < connectionsimagethreshdilate.size(); a++) {
//		vector<Region> contour;
//		Region& region = connectionsimagethreshdilate[a];
//		int regionrowstart = region.rowstart;
//		int regionrowend = region.rowend;
//		//
//		for (int j = connectionsimagethresh.size() - 1; j >= 0; j--) {
//			//
//			Region& region2 = connectionsimagethresh[j];
//			int region2rowstart = region2.rowstart;
//			int region2rowend = region2.rowend;
//			//外接矩形无交集直接过
//			if (region2.rowstart > region.rowend
//				|| region2.rowend < region.rowstart
//				|| Rectangle1s_connectionsimagethreshdilate[a].x>Rectangle1s_connectionsimagethresh[j].x + Rectangle1s_connectionsimagethresh[j].width
//				|| Rectangle1s_connectionsimagethreshdilate[a].x + Rectangle1s_connectionsimagethreshdilate[a].width < Rectangle1s_connectionsimagethresh[j].x
//				) {
//				continue;
//			}
//			//遍历有交集的行，判断对应行上列有没有交集
//			int flagintersection = 0;
//			for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
//				for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
//					if (r1 == r2) {
//						//开始判断列
//						for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
//							for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
//								if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
//									region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
//									) {
//									flagintersection = 1;
//									break;
//								}
//							}
//							if (flagintersection == 1) {
//								break;
//							}
//						}
//						if (flagintersection == 1) {
//							break;
//						}
//					}
//				}
//				if (flagintersection == 1) {
//					break;
//				}
//			}
//			if (flagintersection == 1) {
//				contour.push_back(region2);
//				//connectionsimagethresh中删掉region2
//				connectionsimagethresh.erase(connectionsimagethresh.begin() + j);
//				Rectangle1s_connectionsimagethresh.erase(Rectangle1s_connectionsimagethresh.begin() + j);
//
//			}
//		}
//		//
//		vector<cv::Point> contour_;
//		for (int b = 0; b < contour.size(); b++) {
//			//【实现1】
//			vector<cv::Point> contourb;
//			insgetcontoursobject.TransToRegion_Points(contour[b], contourb);
//			contour_.insert(contour_.end(), contourb.begin(), contourb.end());
//			////【实现2】
//			//vector < vector<cv::Point>> contourb;
//			//insgetcontoursobject.GetContourByRegion(contour[b], contourb,0,0);
//			//for (int c = 0; c < contourb.size(); c++) {
//			//	contour_.insert(contour_.end(), contourb[c].begin(), contourb[c].end());
//			//}
//		}
//		if (contour_.size() > 0) {
//			contoursselect_temp.push_back(contour_);
//		}
//	}
//	//
//	time08 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[5]提取孔的外轮廓和中心坐标
//	cv::Mat contoursselect_temp_mat(height, width, CV_8UC1, cv::Scalar(0));
//	cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
//	//
//	time09 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//	//
//	time10 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	vector<cv::Point2d> center_contoursselect;
//	vector<cv::Point2d> center_contoursselect_confidence;
//	vector<double> contoursselectarea;
//	for (int i = 0; i < contoursselect.size(); i++) {
//		cv::Moments mu = cv::moments(contoursselect[i]);
//		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
//		//
//		contoursselectarea.push_back(cv::contourArea(contoursselect[i]));
//		//
//		if (contoursselectarea.back() > areathresh) {
//			center_contoursselect_confidence.push_back(center_contoursselect.back());
//		}
//	}
//	if (center_contoursselect.size() == 0) {
//		return false;
//	}
//	//
//	time11 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【2】定位网格第一步：提取认为没有疑问一定在网格线上的孔
//	RightCenters.clear();
//	LossCenters.clear();
//	WrongCenters.clear();
//	Labelsofcontours.clear();
//	lines.clear();
//	vector<vector<int>> mapindexes_arround(center_contoursselect_confidence.size());
//	vector<vector<int>> mapindexes_near(center_contoursselect_confidence.size());
//	//
//	for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
//		for (int j = 0; j < center_contoursselect_confidence.size(); j++) {
//			double distance = insmathobject.distancepointpoint(center_contoursselect_confidence[i], center_contoursselect_confidence[j]);
//			if (distance >= disthrelow && distance <= disthrehigh) {
//				mapindexes_arround[i].push_back(j);
//			}
//			if (distance < disthrelow && i != j) {
//				mapindexes_near[i].push_back(j);
//			}
//		}
//	}
//	//
//	vector<cv::Point> pointsright;
//	for (int i = 0; i < mapindexes_arround.size(); i++) {
//		//如果当前点不临近任何点，并且它的周围点也不邻近任何点，可以判为正常点
//		if (mapindexes_near[i].size() == 0) {
//			int flag = 1;
//			//for (int j = 0; j < mapindexes_arround[i].size(); j++) {
//			//	if (mapindexes_near[mapindexes_arround[i][j]].size() > 0) {
//			//		flag == 0;
//			//		break;
//			//	}
//			//}
//			if (flag == 1) {
//				//DrawCross(displaycolor, center_contoursselect[i], 45, 20, cv::Scalar(0, 255, 0));
//				pointsright.push_back(center_contoursselect_confidence[i]);
//			}
//		}
//	}
//
//
//
//
//
//	//【3】定位网格第二步：迭代拟合初步找线
//	//[1]找方向1的线
//	double angle = angleReference;
//	vector<int> flag(pointsright.size(), 1);
//	vector<InsLine> lines_1;
//	InsLine linebase_1;    //最多点合成的一条线
//	int temp = 0;
//	for (int i = 0; i < pointsright.size(); i++) {
//		if (flag[i] == 0) {
//			continue;
//		}
//		//
//		InsLine line(pointsright[i], angle);
//		//
//		vector<cv::Point2d> points = { pointsright[i] };
//		vector<int> pointsindexes = { i };
//		for (int j = 0; j < pointsright.size(); j++) {
//			if (flag[j] == 0) {
//				continue;
//			}
//			//
//			double lineX, lineY;
//			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
//			if (distance < 30 && i != j) {
//				points.push_back(pointsright[j]);
//				pointsindexes.push_back(j);
//				//
//				if (points.size() > 5) {
//					fitLine2D(points, line);
//				}
//			}
//		}
//		//
//		if (points.size() > 5) {
//			for (int a = 0; a < pointsindexes.size(); a++) {
//				flag[pointsindexes[a]] = 0;
//			}
//			//
//			lines_1.push_back(line);
//			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
//			if (points.size() > temp) {
//				temp = points.size();
//				linebase_1 = line;
//			}
//		}
//	}
//	for (int i = lines_1.size() - 1; i >= 0; i--) {
//		InsLine line = lines_1[i];
//		double angle = linebase_1.angle;
//		if (abs(angle - line.angle) > DEG2RAD(1) && abs(angle + PI - line.angle) > DEG2RAD(1) && abs(angle - PI - line.angle) > DEG2RAD(1)) {
//			lines_1.erase(lines_1.begin() + i);
//		}
//	}
//	//
//	if (lines_1.size() == 0) {
//		return false;
//	}
//	//[2]找方向2的线
//	angle = angleReference + halfPI;
//	vector<int> flag2(pointsright.size(), 1);
//	vector<InsLine> lines_2;
//	InsLine linebase_2;    //最多点合成的一条线
//	temp = 0;
//	for (int i = 0; i < pointsright.size(); i++) {
//		if (flag2[i] == 0) {
//			continue;
//		}
//		//
//		InsLine line(pointsright[i], angle);
//		//
//		vector<cv::Point2d> points = { pointsright[i] };
//		vector<int> pointsindexes = { i };
//		for (int j = 0; j < pointsright.size(); j++) {
//			if (flag2[j] == 0) {
//				continue;
//			}
//			//
//			double lineX, lineY;
//			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
//			if (distance < 30 && i != j) {
//				points.push_back(pointsright[j]);
//				pointsindexes.push_back(j);
//				//
//				if (points.size() > 5) {
//					fitLine2D(points, line);
//				}
//			}
//		}
//		if (points.size() > 5) {
//			//
//			for (int a = 0; a < pointsindexes.size(); a++) {
//				flag2[pointsindexes[a]] = 0;
//			}
//			///
//			lines_2.push_back(line);
//			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
//			//
//			if (points.size() > temp) {
//				temp = points.size();
//				linebase_2 = line;
//			}
//		}
//	}
//	for (int i = lines_2.size() - 1; i >= 0; i--) {
//		InsLine line = lines_2[i];
//		double angle = linebase_2.angle;
//		if (abs(angle - line.angle) > DEG2RAD(1) && abs(angle + PI - line.angle) > DEG2RAD(1) && abs(angle - PI - line.angle) > DEG2RAD(15)) {
//			lines_2.erase(lines_2.begin() + i);
//		}
//	}
//	if (lines_2.size() == 0) {
//		return false;
//	}
//
//	////[zhangyuandebug]
//	//cv::Mat displaycolorlinetemp;
//	//cv::cvtColor(inputimage, displaycolorlinetemp, cv::COLOR_BayerGR2BGR);
//	//for (int i = 0; i < lines_1.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 255, 0));
//	//}
//	//for (int i = 0; i < lines_2.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(255, 255, 0));
//	//}
//
//
//
//
//
//	//【4】定位网格第三步：整理线，包括去掉多余、补齐缺失、补齐首尾、排序
//	//
//	//[1]整理方向1的线
//	//计算每条line1和linebase_2的交点
//	vector<cv::Point2d> pointprojection1;
//	for (int i = 0; i < lines_1.size(); i++) {
//		int numPoints; double x, y; double angle;
//		insmathobject.IntersectLineLine(lines_1[i], linebase_2, numPoints, x, y, angle);
//		pointprojection1.emplace_back(x, y);
//	}
//	//整理方向1的线
//	lines_1 = processPoints(pointprojection1, lines_1, 20, 25, 25, linebase_1.angle);
//	//
//	if (lines_1.size() == 0) {
//		return false;
//	}
//	//
//	//[2]整理方向2的线
//	//计算每条line1和它的交点
//	vector<cv::Point2d> pointprojection2;
//	for (int i = 0; i < lines_2.size(); i++) {
//		int numPoints; double x, y; double angle;
//		insmathobject.IntersectLineLine(lines_2[i], linebase_1, numPoints, x, y, angle);
//		pointprojection2.emplace_back(x, y);
//	}
//	////整理方向2的线
//	lines_2 = processPoints(pointprojection2, lines_2, 20, 25, 25, linebase_2.angle);
//	//
//	if (lines_2.size() == 0) {
//		return false;
//	}
//	//
//	//[3]线路排序并给单独标号
//	vector<int> indexvalid_lines1;
//	vector<int> indexvalid_lines2;
//	//[3-1]去除方向1中不在图像内部的线
//	for (int i = 0; i < lines_1.size(); i++) {
//		for (int j = 0; j < lines_2.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1[i], lines_2[j], nump, x, y, angletemp);
//			if (x >= bordershieldsize && y >= bordershieldsize &&
//				x <= width - bordershieldsize && y <= height - bordershieldsize) {
//				indexvalid_lines1.push_back(i);
//				break;
//			}
//		}
//	}
//	std::sort(indexvalid_lines1.begin(), indexvalid_lines1.end());
//	auto last = std::unique(indexvalid_lines1.begin(), indexvalid_lines1.end());
//	indexvalid_lines1.erase(last, indexvalid_lines1.end());
//	//[3-2]去除方向2中不在图像内部的线
//	for (int i = 0; i < lines_2.size(); i++) {
//		for (int j = 0; j < lines_1.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_2[i], lines_1[j], nump, x, y, angletemp);
//			if (x >= bordershieldsize && y >= bordershieldsize &&
//				x <= width - bordershieldsize && y <= height - bordershieldsize) {
//				indexvalid_lines2.push_back(i);
//				break;
//			}
//		}
//	}
//	std::sort(indexvalid_lines2.begin(), indexvalid_lines2.end());
//	last = std::unique(indexvalid_lines2.begin(), indexvalid_lines2.end());
//	indexvalid_lines2.erase(last, indexvalid_lines2.end());
//	//[3-3]方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline1;
//	vector<InsLine> lines_1_sorted;
//	//
//	for (int i = 0; i < indexvalid_lines1.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_1[indexvalid_lines1[i]], linebase_2, nump, x, y, angletemp);
//		//
//		lines_1_sorted.push_back(lines_1[indexvalid_lines1[i]]);
//		intersectionpointsline1.emplace_back(x, y);
//	}
//	//
//	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline1, lines_1_sorted);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline1, lines_1_sorted);
//	}
//	//
//	if (lines_1_sorted.size() == 0) {
//		return false;
//	}
//	//
//	//[3-4]方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline2;
//	vector<InsLine> lines_2_sorted;
//	vector<int> lines_2_sorted_label;
//	//
//	for (int i = 0; i < indexvalid_lines2.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_2[indexvalid_lines2[i]], linebase_1, nump, x, y, angletemp);
//		//
//		lines_2_sorted.push_back(lines_2[indexvalid_lines2[i]]);
//		intersectionpointsline2.emplace_back(x, y);
//	}
//	//
//	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline2, lines_2_sorted);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline2, lines_2_sorted);
//	}
//	//
//	if (lines_2_sorted.size() == 0) {
//		return false;
//	}
//	//
//
//
//
//
//
//
//
//
//	//【5】计算网格交点，并给出每个点的标号
//	//[1]计算linesort1_baselabel和linesort2_baselabel
//	int linesort1_baselabel = -1;
//	for (int i = 0; i < lines_1_sorted.size(); i++) {
//		if (linesort1_baselabel != -1) {
//			break;
//		}
//		//
//		int pointsnums = 0;
//		for (int j = 0; j < lines_2_sorted.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			else {
//				pointsnums++;
//			}
//		}
//		if (pointsnums > 5) {
//			linesort1_baselabel = i;
//		}
//	}
//	//[2]
//	int linesort2_baselabel = -1;
//	for (int i = 0; i < lines_2_sorted.size(); i++) {
//		if (linesort2_baselabel != -1) {
//			break;
//		}
//		//
//		int pointsnums = 0;
//		for (int j = 0; j < lines_1_sorted.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_2_sorted[i], lines_1_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			else {
//				pointsnums++;
//			}
//		}
//		if (pointsnums > 5) {
//			linesort2_baselabel = i;
//		}
//	}
//	//[3]异常角度的线矫正
//	double anglemin_lines_1_sorted = 0;
//	for (int j = 1; j < lines_1_sorted.size() - 1; j++) {
//		if (abs(lines_1_sorted[j].angle - 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
//			abs(lines_1_sorted[j - 1].angle - lines_1_sorted[j + 1].angle) < DEG2RAD(0.2)) {
//			lines_1_sorted[j].angle = 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle);
//			//线路
//			int nump; double angletemp;
//			double x1, y1, x2, y2;
//			insmathobject.IntersectLineLine(lines_1_sorted[j - 1], linebase_2, nump, x1, y1, angletemp);
//			insmathobject.IntersectLineLine(lines_1_sorted[j + 1], linebase_2, nump, x2, y2, angletemp);
//			lines_1_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_1_sorted[j].angle);
//		}
//	}
//	//
//	double anglemin_lines_2_sorted = 0;
//	for (int j = 0; j < lines_2_sorted.size(); j++) {
//		if (abs(lines_2_sorted[j].angle - 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
//			abs(lines_2_sorted[j - 1].angle - lines_2_sorted[j + 1].angle) < DEG2RAD(0.2)) {
//			lines_2_sorted[j].angle = 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle);
//			//线路
//			int nump; double angletemp;
//			double x1, y1, x2, y2;
//			insmathobject.IntersectLineLine(lines_2_sorted[j - 1], linebase_1, nump, x1, y1, angletemp);
//			insmathobject.IntersectLineLine(lines_2_sorted[j + 1], linebase_1, nump, x2, y2, angletemp);
//			lines_2_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_2_sorted[j].angle);
//		}
//	}
//	//[4]计算网格交点
//	vector<cv::Point2d> pointsGriddings;
//	vector<cv::Vec2i> pointsGriddings_labels;
//	for (int i = 0; i < lines_1_sorted.size(); i++) {
//		for (int j = 0; j < lines_2_sorted.size(); j++) {
//			//
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			//
//			pointsGriddings.emplace_back(x, y);
//			pointsGriddings_labels.push_back({ i - linesort1_baselabel,j - linesort2_baselabel });
//		}
//	}
//
//
//
//	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【6】整理处理结果，包括缺失、多余、正确
//	int contoursselectsize = contoursselect.size();
//	//大图耗时项：
//	//遍历网格顶点，计算所有孔中心到网格的距离
//	//最小与距离点还是超限判为丢失点
//	//所有距离没超限的点中选取面积最大的，判为正常结果
//
//	//for (int i = 0; i < pointsGriddings.size(); i++) {
//	//	//
//	//	vector<double> dists(contoursselectsize);
//	//	for (int j = 0; j < contoursselectsize; j++) {
//	//		dists[j] = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
//	//	}
//	//	//丢点
//	//	if (*min_element(dists.begin(), dists.end()) > resultacceptrange) {
//	//		LossCenters.push_back(pointsGriddings[i]);
//	//		LossCenters_labels.push_back(pointsGriddings_labels[i]);
//	//	}
//	//	else {
//	//		////正常点
//	//		////dists做排序，
//	//		////【实现1】稳定版本
//	//		//std::vector<int> indexessort = getSortedIndices(dists);
//	//		//std::vector<double> sorteddists = dists;
//	//		//std::sort(dists.begin(), dists.end());
//	//		//vector<double>areas;
//	//		//for (int j = 0; j < sorteddists.size(); j++) {
//	//		//	if (sorteddists[j]>= resultacceptrange) {
//	//		//		break;
//	//		//	}
//	//		//	areas.push_back(contoursselectarea[min_element(dists.begin(), dists.end()) - dists.begin()]);
//	//		//}
//	//		//int index = indexessort[max_element(areas.begin(), areas.end()) - areas.begin()];
//	//		//RightCenters.push_back(center_contoursselect[index]);
//	//		//RightCenters_labels.push_back(pointsGriddings_labels[i]);
//	//		//RightCentersIndex.push_back(index);
//	//
//	//		//【实现2】
//	//		std::vector<int> indexessort = getSortedIndices(dists);
//	//		vector<double>areas;
//	//		for (int j = 0; j < contoursselectsize; j++) {
//	//			if (dists[indexessort[j]] >= resultacceptrange) {
//	//				break;
//	//			}
//	//			areas.push_back(contoursselectarea[indexessort[j]]);
//	//		}
//	//		int index = indexessort[max_element(areas.begin(), areas.end()) - areas.begin()];
//	//		RightCenters.push_back(center_contoursselect[index]);
//	//		RightCenters_labels.push_back(pointsGriddings_labels[i]);
//	//		RightCentersIndex.push_back(index);
//	//	}
//	//}
//	//
//
//
//	for (int i = 0; i < pointsGriddings.size(); i++) {
//		vector<int> distsallow_indexes;
//		vector<double> dists;
//		vector<double>distsallow_areas;
//		//
//		for (int j = 0; j < contoursselectsize; j++) {
//			if (abs(pointsGriddings[i].x - center_contoursselect[j].x) > resultacceptrange ||
//				abs(pointsGriddings[i].y - center_contoursselect[j].y) > resultacceptrange) {
//				continue;
//			}
//			//
//			double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
//			//
//			if (dist <= resultacceptrange) {
//				distsallow_indexes.push_back(j);
//				dists.push_back(dist);
//				distsallow_areas.push_back(contoursselectarea[j]);
//			}
//		}
//		//
//		if (distsallow_indexes.size() == 0) {
//			//丢点
//			LossCenters.push_back(pointsGriddings[i]);
//			LossCenters_labels.push_back(pointsGriddings_labels[i]);
//		}
//		else {
//			//正常点
//			int index = distsallow_indexes[max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin()];
//			RightCenters.push_back(center_contoursselect[index]);
//			RightCenters_labels.push_back(pointsGriddings_labels[i]);
//			RightCentersIndex.push_back(index);
//		}
//	}
//
//
//	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	for (int i = 0; i < center_contoursselect.size(); i++) {
//		//int j = 0;
//		//for (; j < RightCenters.size(); j++) {
//		//	if (insmathobject.distancepointpoint(center_contoursselect[i], RightCenters[j]) < 1e-3) {
//		//		break;
//		//	}
//		//}
//		//if (j == RightCenters.size()) {
//		//	if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
//		//		center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
//		//		) {
//		//		Labelsofcontours.push_back(-1);
//		//		continue;
//		//	}
//		//	WrongCenters.push_back(center_contoursselect[i]);
//		//	Labelsofcontours.push_back(0);
//		//	WrongCentersIndex.push_back(i);
//		//	//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
//		//}
//		//else {
//		//	Labelsofcontours.push_back(1);
//		//}
//		//
//		if (find(RightCenters.begin(), RightCenters.end(), center_contoursselect[i]) == RightCenters.end()) {
//			if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
//				center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
//				) {
//				Labelsofcontours.push_back(-1);
//				continue;
//			}
//			WrongCenters.push_back(center_contoursselect[i]);
//			Labelsofcontours.push_back(0);
//			WrongCentersIndex.push_back(i);
//
//			//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
//		}
//		else {
//			Labelsofcontours.push_back(1);
//		}
//	}
//	//
//	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	lines.insert(lines.end(), lines_1_sorted.begin(), lines_1_sorted.end());
//	lines.insert(lines.end(), lines_2_sorted.begin(), lines_2_sorted.end());
//	//
//	StandardCenters.clear();
//	for (int i = 0; i < pointsGriddings.size(); i++) {
//		StandardCenters.push_back(pointsGriddings[i]);
//		StandardCenters_labels.push_back(pointsGriddings_labels[i]);
//	}
//
//
//
//	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【7】计算其他输出信息：拟合圆、内接圆、外切圆、boundingbox、minareaboundingbox
//	fitcircles.clear();
//	outercircles.clear();
//	innercircles.clear();
//	if (Ifcountfitcircle) {
//		fitcircles.resize(contoursselect.size());
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::Point2d pdCenter; double dRadius;
//			bool flag = FitCircleWithLeastSquare(contoursselect[i], pdCenter, dRadius);
//			if (flag) {
//				fitcircles[i] = (InsCircle(pdCenter, dRadius));
//			}
//			else {
//				fitcircles[i] = (InsCircle(0, 0, 0));
//			}
//		}
//	}
//	if (Ifcountoutercircle) {
//		outercircles.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			//cv::Point2f center;
//			//float radius;
//			//cv::minEnclosingCircle(contoursselect[i], center, radius);
//			//outercircles[i] = (InsCircle(center, radius));
//			//
//			outercircles[i] = findMinEnclosingCircle(contoursselect[i]);
//		}
//	}
//	if (Ifcountinnercircle) {
//		outercircles.resize(contoursselect.size());
//		//
//		omp_set_num_threads(4);
//#pragma omp parallel for
//		for (int i = 0; i < contoursselect.size(); i++) {
//			innercircles[i] = (countmaxcircle(contoursselect[i]));
//		}
//	}
//	if (Ifcountminareaboundingboxes) {
//		minareaboundingboxes.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::RotatedRect rectangle = cv::minAreaRect(contoursselect[i]);
//			minareaboundingboxes[i] = InsRectangleAffine(rectangle.center.x, rectangle.center.y, rectangle.size.width, rectangle.size.height, DEG2RAD(rectangle.angle));
//		}
//	}
//	if (Ifcountboundingboxes) {
//		boundingboxes.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::Rect rectangle = cv::boundingRect(contoursselect[i]);
//			boundingboxes[i] = InsRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height);
//		}
//	}
//
//
//
//
//
//
//
//
//
//	//////[zhangyuandebug]绘制最终处理结果
//	//cv::Mat displayresult;
//	//cv::cvtColor(inputimage, displayresult, cv::COLOR_GRAY2BGR);
//	//for (int i = 0; i < lines.size(); i++) {
//	//	DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
//	//}
//	//DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
//	//DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
//	//DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
//	////
//
//	//for (int a = 0; a < StandardCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
//	//		to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
//	//}
//
//
//	//for (int a = 0; a < RightCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
//	//		to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
//	//}
//	//for (int a = 0; a < LossCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
//	//		to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
//	//}
//	////
//
//
//
//
//	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//	return true;
//}


float computeMedian(std::vector<float> data) {
	size_t n = data.size();
	if (n == 0) return 0.0f; // 空数组处理

	// 排序
	std::sort(data.begin(), data.end());

	// 计算中位数
	if (n % 2 == 1) {
		return data[n / 2]; // 奇数个，返回中间的数
	}
	else {
		return (data[n / 2 - 1] + data[n / 2]) / 2.0f; // 偶数个，返回中间两个数的均值
	}
}


float computeMean(std::vector<float> data) {
	size_t n = data.size();
	if (n == 0) return 0.0f; // 空数组处理

	// 排序
	double sub = 0;
	for (int i = 0; i < data.size();i++) {
		sub += data[i];
	}
	return sub/ data.size();
}


//加速测试版本
double distancepointpointpow(cv::Point2d start, cv::Point2d end) {
	return (start.y - end.y)*(start.y - end.y) + (start.x - end.x)*(start.x - end.x);
}


void sortPointsByXDifference(std::vector<cv::Point>& pointsright, double x_ref) {
	std::sort(pointsright.begin(), pointsright.end(), [x_ref](const cv::Point2d& a, const cv::Point2d& b) {
		return std::abs(a.x - x_ref) < std::abs(b.x - x_ref);
		});
}
void sortPointsByYDifference(std::vector<cv::Point>& pointsright, double y_ref) {
	std::sort(pointsright.begin(), pointsright.end(), [y_ref](const cv::Point2d& a, const cv::Point2d& b) {
		return std::abs(a.y - y_ref) < std::abs(b.y - y_ref);
		});
}

int getAverageMinIndex(const std::vector<double>& data) {
	if (data.empty()) return -1;  // 空数组直接返回

	// 找到最小值
	double minValue = *std::min_element(data.begin(), data.end());

	// 找到所有最小值的索引
	std::vector<int> minIndices;
	for (size_t i = 0; i < data.size(); ++i) {
		if (abs(data[i] - minValue)<1e-5) {
			minIndices.push_back(i);
		}
	}

	// 计算索引均值
	double avgIndex = std::accumulate(minIndices.begin(), minIndices.end(), 0.0) / minIndices.size();

	return static_cast<int>(std::round(avgIndex));  // 四舍五入返回整数索引
}




////Methole稳定版

bool InsDetectMETHole::Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
	int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
	vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
	vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
	vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
	vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
	vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
	vector<InsLine>& lines,
	int Ifcountfitcircle, vector<InsCircle>& fitcircles,
	int Ifcountoutercircle, vector<InsCircle>& outercircles,
	int Ifcountinnercircle, vector<InsCircle>& innercircles,
	int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
	int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
)
{
	double startgetregionhole = static_cast<double>(cv::getTickCount());


	//【0】
	int height = inputimage.rows;
	int width = inputimage.cols;
	//
	contoursselect.clear();
	Labelsofcontours.clear();
	RightCenters.clear();
	RightCenters_labels.clear();
	RightCentersIndex.clear();
	LossCenters.clear();
	LossCenters_labels.clear();
	WrongCenters.clear();
	WrongCentersIndex.clear();
	StandardCenters.clear();
	StandardCenters_labels.clear();
	lines.clear();
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	//
	double start = static_cast<double>(cv::getTickCount());


	//【1】预处理,分割孔
	//[1]低阈值提取（认为一定要存在这么低的灰度附近才可能存在孔）
	cv::Mat imagethresh;
	cv::threshold(inputimage, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);
	//
	//[2]低阈值区附近膨胀一大圈抠图
	cv::Mat imagethreshdilate;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(radiusreference / 2, radiusreference / 2));
	//

	time01 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//
	cv::dilate(imagethresh, imagethreshdilate, kernel);
	//
	//
	cv::Mat imagetest = inputimage;    //.clone()
	for (int r = 0; r < height; r++) {
		uchar* imagethreshdilatedata = imagethreshdilate.ptr<uchar>(r);
		uchar* imagetestdata = imagetest.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (imagethreshdilatedata[c] == 0) {
				imagetestdata[c] = 255;
			}
		}
	}
	time02 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//[3]高阈值提取（在一定有孔区周围提孔的形状）
	cv::threshold(imagetest, imagethreshdilate, binarythreshhigh, 255, cv::THRESH_BINARY_INV);
	vector<Region>connectionsimagethresh_;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethresh_, 0, 0, -1);	//经过面积筛选的region
	
	time03 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//
	std::vector<Region> connectionsimagethresh;
	seletshapeproto(connectionsimagethresh_, imagethresh, connectionsimagethresh);
	//
	time04 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//[4]开始union操作，孔区就近合并
	//孔区域膨胀unionsize
	if (unionsize > 0) {
		kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
		cv::dilate(imagethreshdilate, imagethreshdilate, kernel);
		//
		time04_5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//膨胀图提region
		std::vector<Region> connectionsimagethreshdilate;
		insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
		//
		time05 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//
		connectionsimagethreshdilate.erase(
			std::remove_if(
				connectionsimagethreshdilate.begin(),
				connectionsimagethreshdilate.end(),
				[areathresh](const auto& item) {
					return item.area < areathresh;
				}),connectionsimagethreshdilate.end());
		//
		time06 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//每个膨胀region找到和它有交集的所有孔区，合并为一个孔
		vector<cv::Rect> Rectangle1s_connectionsimagethreshdilate;
		countimageboundingboxes(connectionsimagethreshdilate, Rectangle1s_connectionsimagethreshdilate);
		vector<cv::Rect> Rectangle1s_connectionsimagethresh;
		countimageboundingboxes(connectionsimagethresh, Rectangle1s_connectionsimagethresh);
		//
		time07 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());


		//////【原始实现】
		//vector<vector<cv::Point>> contoursselect_temp;
		//cv::Mat contoursselect_temp_mat(height, width, CV_8UC1, cv::Scalar(0));
		//for (int a = 0; a < connectionsimagethreshdilate.size(); a++) {
		//	vector<Region> contour;
		//	Region& region = connectionsimagethreshdilate[a];
		//	int regionrowstart = region.rowstart;
		//	int regionrowend = region.rowend;
		//	//
		//	for (int j = connectionsimagethresh.size() - 1; j >= 0; j--) {
		//		//
		//		Region& region2 = connectionsimagethresh[j];
		//		int region2rowstart = region2.rowstart;
		//		int region2rowend = region2.rowend;
		//		//外接矩形无交集直接过
		//		if (region2rowstart > regionrowend
		//			|| region2rowend < regionrowstart
		//			|| Rectangle1s_connectionsimagethreshdilate[a].x>Rectangle1s_connectionsimagethresh[j].x + Rectangle1s_connectionsimagethresh[j].width
		//			|| Rectangle1s_connectionsimagethreshdilate[a].x + Rectangle1s_connectionsimagethreshdilate[a].width < Rectangle1s_connectionsimagethresh[j].x
		//			) {
		//			continue;
		//		}
		//		//
		//		//遍历有交集的行，判断对应行上列有没有交集
		//		int flagintersection = 0;
		//		for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
		//			for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
		//				if (r1 == r2) {
		//					//开始判断列
		//					for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
		//						for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
		//							if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
		//								region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
		//								) {
		//								flagintersection = 1;
		//								break;
		//							}
		//						}
		//						if (flagintersection == 1) {
		//							break;
		//						}
		//					}
		//					if (flagintersection == 1) {
		//						break;
		//					}
		//				}
		//			}
		//			if (flagintersection == 1) {
		//				break;
		//			}
		//		}
		//		if (flagintersection == 1) {
		//			contour.push_back(region2);
		//			//connectionsimagethresh中删掉region2
		//			connectionsimagethresh.erase(connectionsimagethresh.begin() + j);
		//			Rectangle1s_connectionsimagethresh.erase(Rectangle1s_connectionsimagethresh.begin() + j);
		//		}
		//	}
		//	//
		//	vector<cv::Point> contour_;
		//	for (int b = 0; b < contour.size(); b++) {
		//		////【实现1】
		//		vector<cv::Point> contourb;
		//		insgetcontoursobject.TransToRegion_Points(contour[b], contourb);
		//		contour_.insert(contour_.end(), contourb.begin(), contourb.end());
		//		////////【实现2】
		//		//////vector < vector<cv::Point>> contourb;
		//		//////insgetcontoursobject.GetContourByRegion(contour[b], contourb,0,0);
		//		//////for (int c = 0; c < contourb.size(); c++) {
		//		//////	contour_.insert(contour_.end(), contourb[c].begin(), contourb[c].end());
		//		//////}
		//		////////【实现3】
		//		//////insgetcontoursobject.DrawConnection(contour[b], contoursselect_temp_mat, 255);
		//	}
		//	if (contour_.size() > 0) {
		//		contoursselect_temp.push_back(contour_);
		//	}
		//	//if (contour_.size() > 1) {
		//	//	//contoursselect_temp.push_back(contour_);
		//	//	cv::line(contoursselect_temp_mat, cv::Point(contour.front().col_informations.back().back(), contour.front().rowend),
		//	//		cv::Point(contour.back().col_informations.front().front(), contour.back().rowstart), 255, 1);
		//	//}
		//}
		

		//【测试实现】
		vector<vector<Region>> regionsselect_temp;
		//
		double gridSize = radiusreference*5;   //1000 // 可设为根据最大 region 尺寸或经验值
		using GridKey = std::pair<int, int>;
		std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
		for (int i = 0; i < Rectangle1s_connectionsimagethresh.size(); ++i) {
			const cv::Rect& rect = Rectangle1s_connectionsimagethresh[i];
			int gx = rect.x / gridSize;
			int gy = rect.y / gridSize;
			gridMap[{gx, gy}].push_back(i);
		}
		// 主循环
		for (int a = 0; a < connectionsimagethreshdilate.size(); ++a) {
			vector<Region> regions_now;
			Region& region = connectionsimagethreshdilate[a];
			int regionrowstart = region.rowstart;
			int regionrowend = region.rowend;
			//
			const auto& rect_a = Rectangle1s_connectionsimagethreshdilate[a];
			int gx0 = rect_a.x / gridSize;
			int gy0 = rect_a.y / gridSize;
			//
			// 遍历该区域周围3x3格子
			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					GridKey key = { gx0 + dx, gy0 + dy };
					if (gridMap.count(key) == 0) continue;
					auto& index_list = gridMap[key];
					for (int i = index_list.size()- 1; i >= 0; --i) {
						int j = index_list[i];
						//
						Region& region2 = connectionsimagethresh[j];
						int region2rowstart = region2.rowstart;
						int region2rowend = region2.rowend;
						//外接矩形无交集直接过
						if (region2rowstart > regionrowend
							|| region2rowend < regionrowstart
							|| Rectangle1s_connectionsimagethreshdilate[a].x>Rectangle1s_connectionsimagethresh[j].x + Rectangle1s_connectionsimagethresh[j].width
							|| Rectangle1s_connectionsimagethreshdilate[a].x + Rectangle1s_connectionsimagethreshdilate[a].width < Rectangle1s_connectionsimagethresh[j].x
							) {
							continue;
						}
						//
						//遍历有交集的行，判断对应行上列有没有交集
						int flagintersection = 0;
						for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
							for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
								if (r1 == r2) {
									//开始判断列
									for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
										for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
											if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
												region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
												) {
												flagintersection = 1;
												break;
											}
										}
										if (flagintersection == 1) {
											break;
										}
									}
									if (flagintersection == 1) {
										break;
									}
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
						if (flagintersection == 1) {
							regions_now.push_back(region2);
							//
							index_list.erase(index_list.begin() + i);
						}
					}
				}
			}
			//
			regionsselect_temp.push_back(regions_now);
		}

		time08 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		////[5]提取孔的外轮廓和中心坐标
		cv::Mat contoursselect_temp_mat(height, width, CV_8UC1, cv::Scalar(0));
		//////[实现1]
		//vector<vector<cv::Point>> contoursselect_temp;
		//for (int b = 0; b < regionsselect_temp.size(); b++) {
		//	vector<cv::Point> contour_temp;
		//	for (int c = 0; c < regionsselect_temp[b].size();c++) {
		//		vector<cv::Point> contourb;
		//		insgetcontoursobject.TransToRegion_Points(regionsselect_temp[b][c], contourb);
		//		contour_temp.insert(contour_temp.end(), contourb.begin(), contourb.end());
		//	}
		//	if (contour_temp.size()>0) {
		//		contoursselect_temp.push_back(contour_temp);
		//	}
		//}
		//cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
		////[实现2]
		for (int b = 0; b < regionsselect_temp.size(); b++) {
			for (int c = 0; c < regionsselect_temp[b].size(); c++) {
				insgetcontoursobject.DrawConnection(regionsselect_temp[b][c], contoursselect_temp_mat, 255);
			}
			//
			if (regionsselect_temp[b].size()>1) {
				for (int c = 0; c < regionsselect_temp[b].size()-1; c++) {
					cv::line(contoursselect_temp_mat, cv::Point(regionsselect_temp[b][c].col_informations.back().back(), regionsselect_temp[b][c].rowend),
						cv::Point(regionsselect_temp[b][c + 1].col_informations.front().front(), regionsselect_temp[b][c + 1].rowstart), 
						255, 1, 8);

				}
			}
		}
		//
		cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
		time10 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	}
	else {
		TM_ClearComponentLessThanSpecificSize(imagethreshdilate.data, imagethreshdilate.data, imagethreshdilate.cols,
			imagethreshdilate.rows, imagethreshdilate.step, areathresh);
		cv::findContours(imagethreshdilate, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	}

	start = static_cast<double>(cv::getTickCount());
	//
	vector<cv::Point2d> center_contoursselect;
	vector<cv::Point2d> center_contoursselect_confidence;
	vector<double> contoursselectarea;
	for (int i = 0; i < contoursselect.size(); i++) {
		cv::Moments mu = cv::moments(contoursselect[i]);
		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
		//
		contoursselectarea.push_back(cv::contourArea(contoursselect[i]));
		//
		if (contoursselectarea.back() > areathresh) {
			center_contoursselect_confidence.push_back(center_contoursselect.back());
		}
	}
	if (center_contoursselect.size() == 0) {
		return false;
	}
	//
	time11 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【2】定位网格第一步：提取认为没有疑问一定在网格线上的孔
	disthrelow = 0;
	disthrehigh = 10000;

	//
	RightCenters.clear();
	LossCenters.clear();
	WrongCenters.clear();
	Labelsofcontours.clear();
	lines.clear();


	////【实现1】
	//vector<vector<int>> mapindexes_arround(center_contoursselect_confidence.size());
	//vector<vector<int>> mapindexes_near(center_contoursselect_confidence.size());
	//for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
	//	for (int j = 0; j < center_contoursselect_confidence.size(); j++) {
	//		double distance = insmathobject.distancepointpoint(center_contoursselect_confidence[i], center_contoursselect_confidence[j]);
	//		if (distance >= disthrelow && distance <= disthrehigh) {
	//			mapindexes_arround[i].push_back(j);
	//		}
	//		if (distance < disthrelow && i != j) {
	//			mapindexes_near[i].push_back(j);
	//		}
	//	}
	//}
	//time001 = ((double)cv::getTickCount() - start000) / cv::getTickFrequency() * 1000;
	//start000 = static_cast<double>(cv::getTickCount());
	////
	//vector<cv::Point> pointsright;
	//for (int i = 0; i < mapindexes_arround.size(); i++) {
	//	//如果当前点不临近任何点，并且它的周围点也不邻近任何点，可以判为正常点
	//	if (mapindexes_near[i].size() == 0) {
	//		int flag = 1;
	//		//for (int j = 0; j < mapindexes_arround[i].size(); j++) {
	//		//	if (mapindexes_near[mapindexes_arround[i][j]].size() > 0) {
	//		//		flag == 0;
	//		//		break;
	//		//	}
	//		//}
	//		if (flag == 1) {
	//			//DrawCross(displaycolor, center_contoursselect[i], 45, 20, cv::Scalar(0, 255, 0));
	//			pointsright.push_back(center_contoursselect_confidence[i]);
	//		}
	//	}
	//}


	//【实现2】
	vector<cv::Point> pointsright;
	for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
		pointsright.push_back(center_contoursselect_confidence[i]);
	}
	std::sort(pointsright.begin(), pointsright.end(), [](const cv::Point& a, const cv::Point& b) {
		return a.y > b.y;
		});
	int pointsrightsize = pointsright.size();



	time12 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【3】定位网格第二步：迭代拟合初步找线
	sortPointsByYDifference(pointsright, height / 2);
	//
	InsLineSegment Top(cv::Point(0, 0), cv::Point(width, 0));
	InsLineSegment Bottom(cv::Point(0, height), cv::Point(width, height));
	InsLineSegment Left(cv::Point(0, 0), cv::Point(0, height));
	InsLineSegment Right(cv::Point(width, 0), cv::Point(width, height));
	int pitchsize = 80;





	//0402zhangyuantest：提取方向1的线[45度]

	int index_lines__locate_line1 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference), 10, pointsrightcopy);
		//


		for (float angle = RAD2DEG(angleReference) - 1.0; angle < RAD2DEG(angleReference) + 1.0; angle += 0.05) {
			//[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);


			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end())<0.15) {
			index_lines__locate_line1 = getAverageMinIndex(rmss__locate);
		}
	}


	//
	//[1]找方向1的线[45度]
	double angle = DEG2RAD(RAD2DEG(angleReference) - 1.0 + 0.05*index_lines__locate_line1);
	vector<int> flag(pointsright.size(), 1);
	vector<InsLine> lines_1;
	InsLine linebase_1;    //最多点合成的一条线
	int temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);
		
		//动态调整点数阈值,根据当前直线在图像中的线段的长度
		int length = min(width,height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint>0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}
		int numpointsthre = length / pitchsize * 0.5;


		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		//20250424zy
		//int pointsbacky = 0;
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag[j] == 0 ) {    //|| abs(pointsright[j].y- pointsbacky)<pitchsize*0.5
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				//pointsbacky = pointsright[j].y;
				//
				if (points.size()>5) {            // && points.size() % 5==1
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {                //  && rmsline < 15
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag[pointsindexes[a]] = 0;
			}
			//
			lines_1.push_back(line);
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_1 = line;
			}
		}
	}
	////[实现1]
	//for (int i = lines_1.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_1[i];
	//	double angle = linebase_1.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_1.erase(lines_1.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base1 = linebase_1.angle;
	auto is_outlier1 = [angle_base1](const InsLine& line) {
		double diff = fabs(angle_base1 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base1 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base1 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_1.erase(std::remove_if(lines_1.begin(), lines_1.end(), is_outlier1), lines_1.end());
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//[2]找方向2的线
	//0402zhangyuantest：提取方向1的线[45度]
	int index_lines__locate_line2 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference + halfPI), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference + halfPI), 10, pointsrightcopy);
		//
		for (float angle = RAD2DEG(angleReference + halfPI) - 1.0; angle < RAD2DEG(angleReference + halfPI) + 1.0; angle += 0.05) {
			/////[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);




			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
			index_lines__locate_line2 = getAverageMinIndex(rmss__locate);
		}
	}
	angle = DEG2RAD(RAD2DEG(angleReference + halfPI) - 1.0 + 0.05*index_lines__locate_line2);;
	vector<int> flag2(pointsright.size(), 1);
	vector<InsLine> lines_2;
	InsLine linebase_2;    //最多点合成的一条线
	temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag2[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);
		int length = min(width, height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}

		//动态调整点数阈值
		int numpointsthre = length / pitchsize * 0.5;
		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag2[j] == 0) {
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				if (points.size() > 5) {
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {     // && rmsline < 25
			//
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag2[pointsindexes[a]] = 0;
			}
			///
			lines_2.push_back(line);
			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_2 = line;
			}
		}
	}
	//////[实现1]
	//for (int i = lines_2.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_2[i];
	//	double angle = linebase_2.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_2.erase(lines_2.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base2 = linebase_2.angle;
	auto is_outlier2 = [angle_base2](const InsLine& line) {
		double diff = fabs(angle_base2 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base2 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base2 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_2.erase(std::remove_if(lines_2.begin(), lines_2.end(), is_outlier2), lines_2.end());
	//
	if (lines_2.size() == 0) {
		return false;
	}

	///////////////////////[zhangyuandebug]
	//cv::Mat displaycolorlinetemp;
	//cv::cvtColor(inputimage, displaycolorlinetemp, cv::COLOR_BayerGR2BGR);
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 0, 255));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0, 0, 255));
	//}
	//DrawLineIns_color(displaycolorlinetemp, linebase_1, cv::Scalar(0, 0, 255));
	//DrawLineIns_color(displaycolorlinetemp, linebase_2, cv::Scalar(0, 0, 255));
	//DrawCrosses_i(displaycolorlinetemp, pointsright,45,20, cv::Scalar(0, 0, 255),2);




	time13 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	////【4】定位网格第三步：整理线，包括去掉多余、补齐缺失、补齐首尾、排序
	//【4.1】直线排序
	//方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1_;
	vector<InsLine> lines_1_sorted_;
	//
	for (int i = 0; i < lines_1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted_.push_back(lines_1[i]);
		intersectionpointsline1_.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1_, lines_1_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1_, lines_1_sorted_);
	}
	//
	if (lines_1_sorted_.size() == 0) {
		return false;
	}
	//方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2_;
	vector<InsLine> lines_2_sorted_;
	vector<int> lines_2_sorted_label_;
	//
	for (int i = 0; i < lines_2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted_.push_back(lines_2[i]);
		intersectionpointsline2_.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2_, lines_2_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2_, lines_2_sorted_);
	}
	//
	if (lines_2_sorted_.size() == 0) {
		return false;
	}
	//
	lines_1 = lines_1_sorted_;
	lines_2 = lines_2_sorted_;







	time14 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【4.2】计算每条直线与图像边缘交集的线段
	vector<InsLineSegment> linesegment_1;
	vector<InsLineSegment> linesegment_2;
	for (int i = 0; i < lines_1.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_1.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_1.push_back(InsLineSegment({0,0}, { 0,0 }));
		}
	}
	for (int i = 0; i < lines_2.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_2.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_2.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
		}
	}









	time15 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//【4.3】校正line1
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);

	}
	//
	vector<int> indexerase;
	for (int i = lines_1.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x,  y;
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints>0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_1[i - 1].start.x, linesegment_1[i - 1].start.y, InsLine(lines_1[i]));
		double distance_end = insmathobject.distancepointline(linesegment_1[i - 1].end.x, linesegment_1[i - 1].end.y, InsLine(lines_1[i]));
		if (abs(distance_start- distance_end)>pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	std::sort(indexerase.begin(), indexerase.end());
	auto last__1 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__1, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	//
	for (int i = 0; i < indexerase.size(); i++) {
		////zhangyuantest
		//DrawLineIns_color(displaycolorlinetemp, lines_1[indexerase[i]], cv::Scalar(0, 255, 0));
		lines_1.erase(lines_1.begin() + indexerase[i]);
	}
	//
	vector<float> lines_1_sorted_rads;
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1_sorted_rads.push_back(lines_1[i].angle);
	}
	float middlelines_1_sorted_rads = computeMedian(lines_1_sorted_rads);
	linebase_1.angle = middlelines_1_sorted_rads;
	//【4.4】校正line2
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	//
	indexerase.clear();
	for (int i = lines_2.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x, y;
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_2[i - 1].start.x, linesegment_2[i - 1].start.y, InsLine(lines_2[i]));
		double distance_end = insmathobject.distancepointline(linesegment_2[i - 1].end.x, linesegment_2[i - 1].end.y, InsLine(lines_2[i]));
		if (abs(distance_start - distance_end) > pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	//
	std::sort(indexerase.begin(), indexerase.end());
	auto last__2 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__2, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	for (int i = 0; i < indexerase.size(); i++) {
		lines_2.erase(lines_2.begin() + indexerase[i]);
	}
	//
	vector<float> lines_2_sorted_rads;
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2_sorted_rads.push_back(lines_2[i].angle);
	}
	float middlelines_2_sorted_rads = computeMedian(lines_2_sorted_rads);
	linebase_2.angle = middlelines_2_sorted_rads;






	//////[zhangyuandebug]
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 255, 0));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0,255,0));
	//}




	//
	//[1]整理方向1的线
	//计算每条line1和linebase_2的交点
	vector<cv::Point2d> pointprojection1;
	for (int i = 0; i < lines_1.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, numPoints, x, y, angle);
		pointprojection1.emplace_back(x, y);
		//
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);
	}
	//整理方向1的线
	lines_1 = processPoints(pointsright,pointprojection1, lines_1, 25, 150, 150, linebase_1.angle);
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//
	//[2]整理方向2的线
	//计算每条line1和它的交点
	vector<cv::Point2d> pointprojection2;
	for (int i = 0; i < lines_2.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, numPoints, x, y, angle);
		pointprojection2.emplace_back(x, y);
		//
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	////整理方向2的线
	lines_2 = processPoints(pointsright, pointprojection2, lines_2, 25,150, 150, linebase_2.angle);
	//
	if (lines_2.size() == 0) {
		return false;
	}









	time16 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//
	//[3]线路排序并给单独标号
	vector<int> indexvalid_lines1;
	vector<int> indexvalid_lines2;
	//[3-1]去除方向1中不在图像内部的线
	for (int i = 0; i < lines_1.size(); i++) {
		for (int j = 0; j < lines_2.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1[i], lines_2[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines1.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines1.begin(), indexvalid_lines1.end());
	auto last = std::unique(indexvalid_lines1.begin(), indexvalid_lines1.end());
	indexvalid_lines1.erase(last, indexvalid_lines1.end());
	//[3-2]去除方向2中不在图像内部的线
	for (int i = 0; i < lines_2.size(); i++) {
		for (int j = 0; j < lines_1.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2[i], lines_1[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines2.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines2.begin(), indexvalid_lines2.end());
	last = std::unique(indexvalid_lines2.begin(), indexvalid_lines2.end());
	indexvalid_lines2.erase(last, indexvalid_lines2.end());



	//[3-3]方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1;
	vector<InsLine> lines_1_sorted;
	//
	for (int i = 0; i < indexvalid_lines1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[indexvalid_lines1[i]], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted.push_back(lines_1[indexvalid_lines1[i]]);
		intersectionpointsline1.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1, lines_1_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1, lines_1_sorted);
	}
	//
	if (lines_1_sorted.size() == 0) {
		return false;
	}
	//
	//[3-4]方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2;
	vector<InsLine> lines_2_sorted;
	vector<int> lines_2_sorted_label;
	//
	for (int i = 0; i < indexvalid_lines2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[indexvalid_lines2[i]], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted.push_back(lines_2[indexvalid_lines2[i]]);
		intersectionpointsline2.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2, lines_2_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2, lines_2_sorted);
	}
	//
	if (lines_2_sorted.size() == 0) {
		return false;
	}
	//













	time17 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());












	//【5】计算网格交点，并给出每个点的标号
	//[1]计算linesort1_baselabel和linesort2_baselabel
	int linesort1_baselabel = -1;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		if (linesort1_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort1_baselabel = i;
		}
	}
	//[2]
	int linesort2_baselabel = -1;
	for (int i = 0; i < lines_2_sorted.size(); i++) {
		if (linesort2_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_1_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2_sorted[i], lines_1_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort2_baselabel = i;
		}
	}
	//[3]异常角度的线矫正
	double anglemin_lines_1_sorted = 0;
	for (int j = 1; j < lines_1_sorted.size() - 1; j++) {
		if (abs(lines_1_sorted[j].angle - 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_1_sorted[j - 1].angle - lines_1_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_1_sorted[j].angle = 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_1_sorted[j - 1], linebase_2, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_1_sorted[j + 1], linebase_2, nump, x2, y2, angletemp);
			lines_1_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_1_sorted[j].angle);
		}
	}
	//
	double anglemin_lines_2_sorted = 0;
	for (int j = 0; j < lines_2_sorted.size(); j++) {
		if (abs(lines_2_sorted[j].angle - 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_2_sorted[j - 1].angle - lines_2_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_2_sorted[j].angle = 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_2_sorted[j - 1], linebase_1, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_2_sorted[j + 1], linebase_1, nump, x2, y2, angletemp);
			lines_2_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_2_sorted[j].angle);
		}
	}
	//[4]计算网格交点
	vector<cv::Point2d> pointsGriddings;
	vector<cv::Vec2i> pointsGriddings_labels;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			//
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			//
			pointsGriddings.emplace_back(x, y);
			pointsGriddings_labels.push_back({ i - linesort1_baselabel,j - linesort2_baselabel });
		}
	}


















	time18 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());














	//【6】整理处理结果，包括缺失、多余、正确
	int contoursselectsize = contoursselect.size();
	
	////////////【原始实现】
	//vector<int> indexscontoursselect(contoursselectsize);
	//std::iota(indexscontoursselect.begin(), indexscontoursselect.end(), 0);
	//int indexscontoursselectsize = indexscontoursselect.size();
	//vector<int> distsallow_indexes;
	//vector<double> dists;
	//vector<double>distsallow_areas;
	//for (int i = 0; i < pointsGriddings.size(); i++) {
	//	distsallow_indexes.clear();
	//	dists.clear();
	//    distsallow_areas.clear();
	//	//
	//	double pointsGriddingsix = pointsGriddings[i].x;
	//	double pointsGriddingsiy = pointsGriddings[i].y;
	//	//
	//	for (int j = 0; j < indexscontoursselectsize; j++) {
	//		//
	//		if (abs(pointsGriddingsix - center_contoursselect[indexscontoursselect[j]].x) > resultacceptrange ||
	//			abs(pointsGriddingsiy - center_contoursselect[indexscontoursselect[j]].y) > resultacceptrange) {
	//			continue;
	//		}
	//		//
	//		double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[indexscontoursselect[j]]);
	//		//
	//		if (dist <= resultacceptrange) {
	//			distsallow_indexes.push_back(j);
	//			dists.push_back(dist);
	//			distsallow_areas.push_back(contoursselectarea[indexscontoursselect[j]]);
	//		}
	//	}
	//	//
	//	if (distsallow_indexes.size() == 0) {
	//		//丢点
	//		LossCenters.emplace_back(pointsGriddingsix, pointsGriddingsiy);
	//		LossCenters_labels.push_back(pointsGriddings_labels[i]);
	//	}
	//	else {
	//		//正常点
	//		int index = distsallow_indexes[max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin()];
	//		RightCenters.push_back(center_contoursselect[indexscontoursselect[index]]);
	//		RightCenters_labels.push_back(pointsGriddings_labels[i]);
	//		RightCentersIndex.push_back(indexscontoursselect[index]);
	//		//
	//		indexscontoursselect.erase(indexscontoursselect.begin()+ index);
	//		indexscontoursselectsize--;
	//	}
	//}





	////////////【测试实现】
	double gridSize = resultacceptrange*3;     //1000           // 或者用 resultacceptrange 也可以
	using GridKey = std::pair<int, int>;
	std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
	// 构建 spatial grid map
	for (int i = 0; i < center_contoursselect.size(); ++i) {
		int gx = static_cast<int>(center_contoursselect[i].x / gridSize);
		int gy = static_cast<int>(center_contoursselect[i].y / gridSize);
		gridMap[{gx, gy}].push_back(i);
	}
	for (int i = 0; i < pointsGriddings.size(); i++) {
		std::vector<int> distsallow_indexes;
		std::vector<double> dists;
		std::vector<double> distsallow_areas;

		double px = pointsGriddings[i].x;
		double py = pointsGriddings[i].y;
		int gx = static_cast<int>(px / gridSize);
		int gy = static_cast<int>(py / gridSize);

		// 遍历 3x3 邻域格子
		for (int dx = -1; dx <= 1; ++dx) {
			for (int dy = -1; dy <= 1; ++dy) {
				GridKey key = { gx + dx, gy + dy };
				if (gridMap.count(key) == 0) continue;

				const std::vector<int>& candidates = gridMap[key];
				for (int j : candidates) {
					if (std::abs(px - center_contoursselect[j].x) > resultacceptrange ||
						std::abs(py - center_contoursselect[j].y) > resultacceptrange)
						continue;

					double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
					if (dist <= resultacceptrange) {
						distsallow_indexes.push_back(j);
						dists.push_back(dist);
						distsallow_areas.push_back(contoursselectarea[j]);
					}
				}
			}
		}

		if (distsallow_indexes.empty()) {
			LossCenters.emplace_back(px, py);
			LossCenters_labels.push_back(pointsGriddings_labels[i]);
		}
		else {
			int bestIndexInVec = std::max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin();
			int bestIndex = distsallow_indexes[bestIndexInVec];

			RightCenters.push_back(center_contoursselect[bestIndex]);
			RightCenters_labels.push_back(pointsGriddings_labels[i]);
			RightCentersIndex.push_back(bestIndex);

			// 从 gridMap 中删除该元素，防止重复使用
			int gx_best = static_cast<int>(center_contoursselect[bestIndex].x / gridSize);
			int gy_best = static_cast<int>(center_contoursselect[bestIndex].y / gridSize);
			auto& cell = gridMap[{gx_best, gy_best}];
			cell.erase(std::remove(cell.begin(), cell.end(), bestIndex), cell.end());
		}
	}


	for (int i = 0; i < center_contoursselect.size(); i++) {
		//
		if (find(RightCenters.begin(), RightCenters.end(), center_contoursselect[i])== RightCenters. end()) {
			if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
				center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
				) {
				Labelsofcontours.push_back(-1);
				continue;
			}
			WrongCenters.push_back(center_contoursselect[i]);
			Labelsofcontours.push_back(0);
			WrongCentersIndex.push_back(i);

			//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
		}
		else {
			Labelsofcontours.push_back(1);
		}
	}
	//
	lines.insert(lines.end(), lines_1_sorted.begin(), lines_1_sorted.end());
	lines.insert(lines.end(), lines_2_sorted.begin(), lines_2_sorted.end());
	//
	StandardCenters.clear();
	for (int i = 0; i < pointsGriddings.size(); i++) {
		StandardCenters.push_back(pointsGriddings[i]);
		StandardCenters_labels.push_back(pointsGriddings_labels[i]);
	}


	time19 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【7】计算其他输出信息：拟合圆、内接圆、外切圆、boundingbox、minareaboundingbox
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	if (Ifcountfitcircle) {
		fitcircles.resize(contoursselect.size());
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Point2d pdCenter; double dRadius;
			bool flag = FitCircleWithLeastSquare(contoursselect[i], pdCenter, dRadius);
			if (flag) {
				fitcircles[i] = (InsCircle(pdCenter, dRadius));
			}
			else {
				fitcircles[i] = (InsCircle(0, 0, 0));
			}
		}
	}
	if (Ifcountoutercircle) {
		outercircles.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			outercircles[i] = findMinEnclosingCircle(contoursselect[i]);
		}
	}
	if (Ifcountinnercircle) {
		outercircles.resize(contoursselect.size());
		//
//omp_set_num_threads(4);
//#pragma omp parallel for
		for (int i = 0; i < contoursselect.size(); i++) {
			innercircles[i] = (countmaxcircle(contoursselect[i]));
		}
	}
	if (Ifcountminareaboundingboxes) {
		minareaboundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::RotatedRect rectangle = cv::minAreaRect(contoursselect[i]);
			minareaboundingboxes[i] = InsRectangleAffine(rectangle.center.x, rectangle.center.y, rectangle.size.width, rectangle.size.height, DEG2RAD(rectangle.angle));
		}
	}
	if (Ifcountboundingboxes) {
		boundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Rect rectangle = cv::boundingRect(contoursselect[i]);
			boundingboxes[i] = InsRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height);
		}
	}









	////[zhangyuandebug]绘制最终处理结果
	cv::Mat displayresult;
	cv::cvtColor(inputimage, displayresult, cv::COLOR_GRAY2BGR);
	for (int i = 0; i < lines.size(); i++) {
		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
	}
	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
	

	//for (int a = 0; a < StandardCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
	//		to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
	//}


	for (int a = 0; a < RightCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
			to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
	}
	for (int a = 0; a < LossCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
			to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
	}
	





	time20 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	timegetregionhole = ((double)cv::getTickCount() - startgetregionhole) / cv::getTickFrequency() * 1000;

	return true;
}









////Methole:支持任意角度网格

bool InsDetectMETHole::Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
	int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference_1, double angleReference_2, int bordershieldsize, int resultacceptrange, int unionsize,
	vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
	vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
	vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
	vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
	vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
	vector<InsLine>& lines,
	int Ifcountfitcircle, vector<InsCircle>& fitcircles,
	int Ifcountoutercircle, vector<InsCircle>& outercircles,
	int Ifcountinnercircle, vector<InsCircle>& innercircles,
	int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
	int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
)
{
	double startgetregionhole = static_cast<double>(cv::getTickCount());


	//【0】
	int height = inputimage.rows;
	int width = inputimage.cols;
	//
	contoursselect.clear();
	Labelsofcontours.clear();
	RightCenters.clear();
	RightCenters_labels.clear();
	RightCentersIndex.clear();
	LossCenters.clear();
	LossCenters_labels.clear();
	WrongCenters.clear();
	WrongCentersIndex.clear();
	StandardCenters.clear();
	StandardCenters_labels.clear();
	lines.clear();
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	//
	double start = static_cast<double>(cv::getTickCount());


	//【1】预处理,分割孔
	//[1]低阈值提取（认为一定要存在这么低的灰度附近才可能存在孔）
	cv::Mat imagethresh;
	cv::threshold(inputimage, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);
	//
	//[2]低阈值区附近膨胀一大圈抠图
	cv::Mat imagethreshdilate;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(radiusreference / 2, radiusreference / 2));
	//

	time01 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//
	cv::dilate(imagethresh, imagethreshdilate, kernel);
	//
	//
	cv::Mat imagetest = inputimage;    //.clone()
	for (int r = 0; r < height; r++) {
		uchar* imagethreshdilatedata = imagethreshdilate.ptr<uchar>(r);
		uchar* imagetestdata = imagetest.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (imagethreshdilatedata[c] == 0) {
				imagetestdata[c] = 255;
			}
		}
	}
	time02 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//[3]高阈值提取（在一定有孔区周围提孔的形状）
	cv::threshold(imagetest, imagethreshdilate, binarythreshhigh, 255, cv::THRESH_BINARY_INV);
	vector<Region>connectionsimagethresh_;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethresh_, 0, 0, -1);	//经过面积筛选的region

	time03 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//
	std::vector<Region> connectionsimagethresh;
	seletshapeproto(connectionsimagethresh_, imagethresh, connectionsimagethresh);
	//
	time04 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	//[4]开始union操作，孔区就近合并
	//孔区域膨胀unionsize
	if (unionsize > 0) {
		kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
		cv::dilate(imagethreshdilate, imagethreshdilate, kernel);
		//
		time04_5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//膨胀图提region
		std::vector<Region> connectionsimagethreshdilate;
		insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
		//
		time05 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//
		connectionsimagethreshdilate.erase(
			std::remove_if(
				connectionsimagethreshdilate.begin(),
				connectionsimagethreshdilate.end(),
				[areathresh](const auto& item) {
					return item.area < areathresh;
				}), connectionsimagethreshdilate.end());
		//
		time06 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		//每个膨胀region找到和它有交集的所有孔区，合并为一个孔
		vector<cv::Rect> Rectangle1s_connectionsimagethreshdilate;
		countimageboundingboxes(connectionsimagethreshdilate, Rectangle1s_connectionsimagethreshdilate);
		vector<cv::Rect> Rectangle1s_connectionsimagethresh;
		countimageboundingboxes(connectionsimagethresh, Rectangle1s_connectionsimagethresh);
		//
		time07 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());


		//【测试实现】
		vector<vector<Region>> regionsselect_temp;
		//
		double gridSize = radiusreference * 5;   //1000 // 可设为根据最大 region 尺寸或经验值
		using GridKey = std::pair<int, int>;
		std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
		for (int i = 0; i < Rectangle1s_connectionsimagethresh.size(); ++i) {
			const cv::Rect& rect = Rectangle1s_connectionsimagethresh[i];
			int gx = rect.x / gridSize;
			int gy = rect.y / gridSize;
			gridMap[{gx, gy}].push_back(i);
		}
		// 主循环
		for (int a = 0; a < connectionsimagethreshdilate.size(); ++a) {
			vector<Region> regions_now;
			Region& region = connectionsimagethreshdilate[a];
			int regionrowstart = region.rowstart;
			int regionrowend = region.rowend;
			//
			const auto& rect_a = Rectangle1s_connectionsimagethreshdilate[a];
			int gx0 = rect_a.x / gridSize;
			int gy0 = rect_a.y / gridSize;
			//
			// 遍历该区域周围3x3格子
			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					GridKey key = { gx0 + dx, gy0 + dy };
					if (gridMap.count(key) == 0) continue;
					auto& index_list = gridMap[key];
					for (int i = index_list.size() - 1; i >= 0; --i) {
						int j = index_list[i];
						//
						Region& region2 = connectionsimagethresh[j];
						int region2rowstart = region2.rowstart;
						int region2rowend = region2.rowend;
						//外接矩形无交集直接过
						if (region2rowstart > regionrowend
							|| region2rowend < regionrowstart
							|| Rectangle1s_connectionsimagethreshdilate[a].x>Rectangle1s_connectionsimagethresh[j].x + Rectangle1s_connectionsimagethresh[j].width
							|| Rectangle1s_connectionsimagethreshdilate[a].x + Rectangle1s_connectionsimagethreshdilate[a].width < Rectangle1s_connectionsimagethresh[j].x
							) {
							continue;
						}
						//
						//遍历有交集的行，判断对应行上列有没有交集
						int flagintersection = 0;
						for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
							for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
								if (r1 == r2) {
									//开始判断列
									for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
										for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
											if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
												region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
												) {
												flagintersection = 1;
												break;
											}
										}
										if (flagintersection == 1) {
											break;
										}
									}
									if (flagintersection == 1) {
										break;
									}
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
						if (flagintersection == 1) {
							regions_now.push_back(region2);
							//
							index_list.erase(index_list.begin() + i);
						}
					}
				}
			}
			//
			regionsselect_temp.push_back(regions_now);
		}

		time08 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());
		////[5]提取孔的外轮廓和中心坐标
		cv::Mat contoursselect_temp_mat(height, width, CV_8UC1, cv::Scalar(0));
		//////[实现1]
		//vector<vector<cv::Point>> contoursselect_temp;
		//for (int b = 0; b < regionsselect_temp.size(); b++) {
		//	vector<cv::Point> contour_temp;
		//	for (int c = 0; c < regionsselect_temp[b].size();c++) {
		//		vector<cv::Point> contourb;
		//		insgetcontoursobject.TransToRegion_Points(regionsselect_temp[b][c], contourb);
		//		contour_temp.insert(contour_temp.end(), contourb.begin(), contourb.end());
		//	}
		//	if (contour_temp.size()>0) {
		//		contoursselect_temp.push_back(contour_temp);
		//	}
		//}
		//cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
		////[实现2]
		for (int b = 0; b < regionsselect_temp.size(); b++) {
			for (int c = 0; c < regionsselect_temp[b].size(); c++) {
				insgetcontoursobject.DrawConnection(regionsselect_temp[b][c], contoursselect_temp_mat, 255);
			}
			//
			if (regionsselect_temp[b].size() > 1) {
				for (int c = 0; c < regionsselect_temp[b].size() - 1; c++) {
					cv::line(contoursselect_temp_mat, cv::Point(regionsselect_temp[b][c].col_informations.back().back(), regionsselect_temp[b][c].rowend),
						cv::Point(regionsselect_temp[b][c + 1].col_informations.front().front(), regionsselect_temp[b][c + 1].rowstart),
						255, 1, 8);

				}
			}
		}
		//
		cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
		time10 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	}
	else {
		TM_ClearComponentLessThanSpecificSize(imagethreshdilate.data, imagethreshdilate.data, imagethreshdilate.cols,
			imagethreshdilate.rows, imagethreshdilate.step, areathresh);
		cv::findContours(imagethreshdilate, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	}

	start = static_cast<double>(cv::getTickCount());
	//
	vector<cv::Point2d> center_contoursselect;
	vector<cv::Point2d> center_contoursselect_confidence;
	vector<double> contoursselectarea;
	for (int i = 0; i < contoursselect.size(); i++) {
		cv::Moments mu = cv::moments(contoursselect[i]);
		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
		//
		contoursselectarea.push_back(cv::contourArea(contoursselect[i]));
		//
		if (contoursselectarea.back() > areathresh) {
			center_contoursselect_confidence.push_back(center_contoursselect.back());
		}
	}
	if (center_contoursselect.size() == 0) {
		return false;
	}
	//
	time11 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【2】定位网格第一步：提取认为没有疑问一定在网格线上的孔
	disthrelow = 0;
	disthrehigh = 10000;

	//
	RightCenters.clear();
	LossCenters.clear();
	WrongCenters.clear();
	Labelsofcontours.clear();
	lines.clear();


	////【实现1】
	//vector<vector<int>> mapindexes_arround(center_contoursselect_confidence.size());
	//vector<vector<int>> mapindexes_near(center_contoursselect_confidence.size());
	//for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
	//	for (int j = 0; j < center_contoursselect_confidence.size(); j++) {
	//		double distance = insmathobject.distancepointpoint(center_contoursselect_confidence[i], center_contoursselect_confidence[j]);
	//		if (distance >= disthrelow && distance <= disthrehigh) {
	//			mapindexes_arround[i].push_back(j);
	//		}
	//		if (distance < disthrelow && i != j) {
	//			mapindexes_near[i].push_back(j);
	//		}
	//	}
	//}
	//time001 = ((double)cv::getTickCount() - start000) / cv::getTickFrequency() * 1000;
	//start000 = static_cast<double>(cv::getTickCount());
	////
	//vector<cv::Point> pointsright;
	//for (int i = 0; i < mapindexes_arround.size(); i++) {
	//	//如果当前点不临近任何点，并且它的周围点也不邻近任何点，可以判为正常点
	//	if (mapindexes_near[i].size() == 0) {
	//		int flag = 1;
	//		//for (int j = 0; j < mapindexes_arround[i].size(); j++) {
	//		//	if (mapindexes_near[mapindexes_arround[i][j]].size() > 0) {
	//		//		flag == 0;
	//		//		break;
	//		//	}
	//		//}
	//		if (flag == 1) {
	//			//DrawCross(displaycolor, center_contoursselect[i], 45, 20, cv::Scalar(0, 255, 0));
	//			pointsright.push_back(center_contoursselect_confidence[i]);
	//		}
	//	}
	//}


	//【实现2】
	vector<cv::Point> pointsright;
	for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
		pointsright.push_back(center_contoursselect_confidence[i]);
	}
	std::sort(pointsright.begin(), pointsright.end(), [](const cv::Point& a, const cv::Point& b) {
		return a.y > b.y;
		});
	int pointsrightsize = pointsright.size();



	time12 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【3】定位网格第二步：迭代拟合初步找线
	sortPointsByYDifference(pointsright, height / 2);
	//
	InsLineSegment Top(cv::Point(0, 0), cv::Point(width, 0));
	InsLineSegment Bottom(cv::Point(0, height), cv::Point(width, height));
	InsLineSegment Left(cv::Point(0, 0), cv::Point(0, height));
	InsLineSegment Right(cv::Point(width, 0), cv::Point(width, height));
	int pitchsize = 80;





	//0402zhangyuantest：提取方向1的线[angleReference_1]

	int index_lines__locate_line1 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference_1), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference_1), 10, pointsrightcopy);
		//


		for (float angle = RAD2DEG(angleReference_1) - 1.0; angle < RAD2DEG(angleReference_1) + 1.0; angle += 0.05) {
			//[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);


			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
			index_lines__locate_line1 = getAverageMinIndex(rmss__locate);
		}
	}


	//
	//[1]找方向1的线[angleReference_1]
	double angle = DEG2RAD(RAD2DEG(angleReference_1) - 1.0 + 0.05*index_lines__locate_line1);
	vector<int> flag(pointsright.size(), 1);
	vector<InsLine> lines_1;
	InsLine linebase_1;    //最多点合成的一条线
	int temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);

		//动态调整点数阈值,根据当前直线在图像中的线段的长度
		int length = min(width, height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}
		int numpointsthre = length / pitchsize * 0.5;


		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		//20250424zy
		//int pointsbacky = 0;
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag[j] == 0) {    //|| abs(pointsright[j].y- pointsbacky)<pitchsize*0.5
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				//pointsbacky = pointsright[j].y;
				//
				if (points.size() > 5) {            // && points.size() % 5==1
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {                //  && rmsline < 15
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag[pointsindexes[a]] = 0;
			}
			//
			lines_1.push_back(line);
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_1 = line;
			}
		}
	}
	////[实现1]
	//for (int i = lines_1.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_1[i];
	//	double angle = linebase_1.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_1.erase(lines_1.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base1 = linebase_1.angle;
	auto is_outlier1 = [angle_base1](const InsLine& line) {
		double diff = fabs(angle_base1 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base1 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base1 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_1.erase(std::remove_if(lines_1.begin(), lines_1.end(), is_outlier1), lines_1.end());
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//[2]找方向2的线
	//0402zhangyuantest：提取方向2的线[angleReference_2]
	int index_lines__locate_line2 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference_2), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference_2), 10, pointsrightcopy);
		//
		for (float angle = RAD2DEG(angleReference_2) - 1.0; angle < RAD2DEG(angleReference_2) + 1.0; angle += 0.05) {
			/////[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);




			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
			index_lines__locate_line2 = getAverageMinIndex(rmss__locate);
		}
	}
	angle = DEG2RAD(RAD2DEG(angleReference_2) - 1.0 + 0.05*index_lines__locate_line2);;
	vector<int> flag2(pointsright.size(), 1);
	vector<InsLine> lines_2;
	InsLine linebase_2;    //最多点合成的一条线
	temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag2[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);
		int length = min(width, height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}

		//动态调整点数阈值
		int numpointsthre = length / pitchsize * 0.5;
		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag2[j] == 0) {
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				if (points.size() > 5) {
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {     // && rmsline < 25
			//
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag2[pointsindexes[a]] = 0;
			}
			///
			lines_2.push_back(line);
			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_2 = line;
			}
		}
	}
	//////[实现1]
	//for (int i = lines_2.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_2[i];
	//	double angle = linebase_2.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_2.erase(lines_2.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base2 = linebase_2.angle;
	auto is_outlier2 = [angle_base2](const InsLine& line) {
		double diff = fabs(angle_base2 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base2 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base2 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_2.erase(std::remove_if(lines_2.begin(), lines_2.end(), is_outlier2), lines_2.end());
	//
	if (lines_2.size() == 0) {
		return false;
	}

	///////////////////////[zhangyuandebug]
	//cv::Mat displaycolorlinetemp;
	//cv::cvtColor(inputimage, displaycolorlinetemp, cv::COLOR_BayerGR2BGR);
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 0, 255));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0, 0, 255));
	//}
	//DrawLineIns_color(displaycolorlinetemp, linebase_1, cv::Scalar(0, 0, 255));
	//DrawLineIns_color(displaycolorlinetemp, linebase_2, cv::Scalar(0, 0, 255));
	//DrawCrosses_i(displaycolorlinetemp, pointsright,45,20, cv::Scalar(0, 0, 255),2);




	time13 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	////【4】定位网格第三步：整理线，包括去掉多余、补齐缺失、补齐首尾、排序
	//【4.1】直线排序
	//方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1_;
	vector<InsLine> lines_1_sorted_;
	//
	for (int i = 0; i < lines_1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted_.push_back(lines_1[i]);
		intersectionpointsline1_.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1_, lines_1_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1_, lines_1_sorted_);
	}
	//
	if (lines_1_sorted_.size() == 0) {
		return false;
	}
	//方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2_;
	vector<InsLine> lines_2_sorted_;
	vector<int> lines_2_sorted_label_;
	//
	for (int i = 0; i < lines_2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted_.push_back(lines_2[i]);
		intersectionpointsline2_.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2_, lines_2_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2_, lines_2_sorted_);
	}
	//
	if (lines_2_sorted_.size() == 0) {
		return false;
	}
	//
	lines_1 = lines_1_sorted_;
	lines_2 = lines_2_sorted_;







	time14 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【4.2】计算每条直线与图像边缘交集的线段
	vector<InsLineSegment> linesegment_1;
	vector<InsLineSegment> linesegment_2;
	for (int i = 0; i < lines_1.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_1.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_1.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
		}
	}
	for (int i = 0; i < lines_2.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_2.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_2.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
		}
	}









	time15 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//【4.3】校正line1
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);

	}
	//
	vector<int> indexerase;
	for (int i = lines_1.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x, y;
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_1[i - 1].start.x, linesegment_1[i - 1].start.y, InsLine(lines_1[i]));
		double distance_end = insmathobject.distancepointline(linesegment_1[i - 1].end.x, linesegment_1[i - 1].end.y, InsLine(lines_1[i]));
		if (abs(distance_start - distance_end) > pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	std::sort(indexerase.begin(), indexerase.end());
	auto last__1 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__1, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	//
	for (int i = 0; i < indexerase.size(); i++) {
		////zhangyuantest
		//DrawLineIns_color(displaycolorlinetemp, lines_1[indexerase[i]], cv::Scalar(0, 255, 0));
		lines_1.erase(lines_1.begin() + indexerase[i]);
	}
	//
	vector<float> lines_1_sorted_rads;
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1_sorted_rads.push_back(lines_1[i].angle);
	}
	float middlelines_1_sorted_rads = computeMedian(lines_1_sorted_rads);
	linebase_1.angle = middlelines_1_sorted_rads;
	//【4.4】校正line2
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	//
	indexerase.clear();
	for (int i = lines_2.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x, y;
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_2[i - 1].start.x, linesegment_2[i - 1].start.y, InsLine(lines_2[i]));
		double distance_end = insmathobject.distancepointline(linesegment_2[i - 1].end.x, linesegment_2[i - 1].end.y, InsLine(lines_2[i]));
		if (abs(distance_start - distance_end) > pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	//
	std::sort(indexerase.begin(), indexerase.end());
	auto last__2 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__2, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	for (int i = 0; i < indexerase.size(); i++) {
		lines_2.erase(lines_2.begin() + indexerase[i]);
	}
	//
	vector<float> lines_2_sorted_rads;
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2_sorted_rads.push_back(lines_2[i].angle);
	}
	float middlelines_2_sorted_rads = computeMedian(lines_2_sorted_rads);
	linebase_2.angle = middlelines_2_sorted_rads;






	//////[zhangyuandebug]
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 255, 0));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0,255,0));
	//}




	//
	//[1]整理方向1的线
	//计算每条line1和linebase_2的交点
	vector<cv::Point2d> pointprojection1;
	for (int i = 0; i < lines_1.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, numPoints, x, y, angle);
		pointprojection1.emplace_back(x, y);
		//
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);
	}
	//整理方向1的线
	lines_1 = processPoints(pointsright, pointprojection1, lines_1, 25, 150, 150, linebase_1.angle);
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//
	//[2]整理方向2的线
	//计算每条line1和它的交点
	vector<cv::Point2d> pointprojection2;
	for (int i = 0; i < lines_2.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, numPoints, x, y, angle);
		pointprojection2.emplace_back(x, y);
		//
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	////整理方向2的线
	lines_2 = processPoints(pointsright, pointprojection2, lines_2, 25, 150, 150, linebase_2.angle);
	//
	if (lines_2.size() == 0) {
		return false;
	}









	time16 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//
	//[3]线路排序并给单独标号
	vector<int> indexvalid_lines1;
	vector<int> indexvalid_lines2;
	//[3-1]去除方向1中不在图像内部的线
	for (int i = 0; i < lines_1.size(); i++) {
		for (int j = 0; j < lines_2.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1[i], lines_2[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines1.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines1.begin(), indexvalid_lines1.end());
	auto last = std::unique(indexvalid_lines1.begin(), indexvalid_lines1.end());
	indexvalid_lines1.erase(last, indexvalid_lines1.end());
	//[3-2]去除方向2中不在图像内部的线
	for (int i = 0; i < lines_2.size(); i++) {
		for (int j = 0; j < lines_1.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2[i], lines_1[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines2.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines2.begin(), indexvalid_lines2.end());
	last = std::unique(indexvalid_lines2.begin(), indexvalid_lines2.end());
	indexvalid_lines2.erase(last, indexvalid_lines2.end());



	//[3-3]方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1;
	vector<InsLine> lines_1_sorted;
	//
	for (int i = 0; i < indexvalid_lines1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[indexvalid_lines1[i]], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted.push_back(lines_1[indexvalid_lines1[i]]);
		intersectionpointsline1.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1, lines_1_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1, lines_1_sorted);
	}
	//
	if (lines_1_sorted.size() == 0) {
		return false;
	}
	//
	//[3-4]方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2;
	vector<InsLine> lines_2_sorted;
	vector<int> lines_2_sorted_label;
	//
	for (int i = 0; i < indexvalid_lines2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[indexvalid_lines2[i]], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted.push_back(lines_2[indexvalid_lines2[i]]);
		intersectionpointsline2.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2, lines_2_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2, lines_2_sorted);
	}
	//
	if (lines_2_sorted.size() == 0) {
		return false;
	}
	//













	time17 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());












	//【5】计算网格交点，并给出每个点的标号
	//[1]计算linesort1_baselabel和linesort2_baselabel
	int linesort1_baselabel = -1;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		if (linesort1_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort1_baselabel = i;
		}
	}
	//[2]
	int linesort2_baselabel = -1;
	for (int i = 0; i < lines_2_sorted.size(); i++) {
		if (linesort2_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_1_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2_sorted[i], lines_1_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort2_baselabel = i;
		}
	}
	//[3]异常角度的线矫正
	double anglemin_lines_1_sorted = 0;
	for (int j = 1; j < lines_1_sorted.size() - 1; j++) {
		if (abs(lines_1_sorted[j].angle - 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_1_sorted[j - 1].angle - lines_1_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_1_sorted[j].angle = 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_1_sorted[j - 1], linebase_2, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_1_sorted[j + 1], linebase_2, nump, x2, y2, angletemp);
			lines_1_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_1_sorted[j].angle);
		}
	}
	//
	double anglemin_lines_2_sorted = 0;
	for (int j = 0; j < lines_2_sorted.size(); j++) {
		if (abs(lines_2_sorted[j].angle - 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_2_sorted[j - 1].angle - lines_2_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_2_sorted[j].angle = 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_2_sorted[j - 1], linebase_1, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_2_sorted[j + 1], linebase_1, nump, x2, y2, angletemp);
			lines_2_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_2_sorted[j].angle);
		}
	}
	//[4]计算网格交点
	vector<cv::Point2d> pointsGriddings;
	vector<cv::Vec2i> pointsGriddings_labels;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			//
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			//
			pointsGriddings.emplace_back(x, y);
			pointsGriddings_labels.push_back({ i - linesort1_baselabel,j - linesort2_baselabel });
		}
	}


















	time18 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());














	//【6】整理处理结果，包括缺失、多余、正确
	int contoursselectsize = contoursselect.size();

	////////////【原始实现】
	//vector<int> indexscontoursselect(contoursselectsize);
	//std::iota(indexscontoursselect.begin(), indexscontoursselect.end(), 0);
	//int indexscontoursselectsize = indexscontoursselect.size();
	//vector<int> distsallow_indexes;
	//vector<double> dists;
	//vector<double>distsallow_areas;
	//for (int i = 0; i < pointsGriddings.size(); i++) {
	//	distsallow_indexes.clear();
	//	dists.clear();
	//    distsallow_areas.clear();
	//	//
	//	double pointsGriddingsix = pointsGriddings[i].x;
	//	double pointsGriddingsiy = pointsGriddings[i].y;
	//	//
	//	for (int j = 0; j < indexscontoursselectsize; j++) {
	//		//
	//		if (abs(pointsGriddingsix - center_contoursselect[indexscontoursselect[j]].x) > resultacceptrange ||
	//			abs(pointsGriddingsiy - center_contoursselect[indexscontoursselect[j]].y) > resultacceptrange) {
	//			continue;
	//		}
	//		//
	//		double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[indexscontoursselect[j]]);
	//		//
	//		if (dist <= resultacceptrange) {
	//			distsallow_indexes.push_back(j);
	//			dists.push_back(dist);
	//			distsallow_areas.push_back(contoursselectarea[indexscontoursselect[j]]);
	//		}
	//	}
	//	//
	//	if (distsallow_indexes.size() == 0) {
	//		//丢点
	//		LossCenters.emplace_back(pointsGriddingsix, pointsGriddingsiy);
	//		LossCenters_labels.push_back(pointsGriddings_labels[i]);
	//	}
	//	else {
	//		//正常点
	//		int index = distsallow_indexes[max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin()];
	//		RightCenters.push_back(center_contoursselect[indexscontoursselect[index]]);
	//		RightCenters_labels.push_back(pointsGriddings_labels[i]);
	//		RightCentersIndex.push_back(indexscontoursselect[index]);
	//		//
	//		indexscontoursselect.erase(indexscontoursselect.begin()+ index);
	//		indexscontoursselectsize--;
	//	}
	//}





	////////////【测试实现】
	double gridSize = resultacceptrange * 3;     //1000           // 或者用 resultacceptrange 也可以
	using GridKey = std::pair<int, int>;
	std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
	// 构建 spatial grid map
	for (int i = 0; i < center_contoursselect.size(); ++i) {
		int gx = static_cast<int>(center_contoursselect[i].x / gridSize);
		int gy = static_cast<int>(center_contoursselect[i].y / gridSize);
		gridMap[{gx, gy}].push_back(i);
	}
	for (int i = 0; i < pointsGriddings.size(); i++) {
		std::vector<int> distsallow_indexes;
		std::vector<double> dists;
		std::vector<double> distsallow_areas;

		double px = pointsGriddings[i].x;
		double py = pointsGriddings[i].y;
		int gx = static_cast<int>(px / gridSize);
		int gy = static_cast<int>(py / gridSize);

		// 遍历 3x3 邻域格子
		for (int dx = -1; dx <= 1; ++dx) {
			for (int dy = -1; dy <= 1; ++dy) {
				GridKey key = { gx + dx, gy + dy };
				if (gridMap.count(key) == 0) continue;

				const std::vector<int>& candidates = gridMap[key];
				for (int j : candidates) {
					if (std::abs(px - center_contoursselect[j].x) > resultacceptrange ||
						std::abs(py - center_contoursselect[j].y) > resultacceptrange)
						continue;

					double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
					if (dist <= resultacceptrange) {
						distsallow_indexes.push_back(j);
						dists.push_back(dist);
						distsallow_areas.push_back(contoursselectarea[j]);
					}
				}
			}
		}

		if (distsallow_indexes.empty()) {
			LossCenters.emplace_back(px, py);
			LossCenters_labels.push_back(pointsGriddings_labels[i]);
		}
		else {
			int bestIndexInVec = std::max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin();
			int bestIndex = distsallow_indexes[bestIndexInVec];

			RightCenters.push_back(center_contoursselect[bestIndex]);
			RightCenters_labels.push_back(pointsGriddings_labels[i]);
			RightCentersIndex.push_back(bestIndex);

			// 从 gridMap 中删除该元素，防止重复使用
			int gx_best = static_cast<int>(center_contoursselect[bestIndex].x / gridSize);
			int gy_best = static_cast<int>(center_contoursselect[bestIndex].y / gridSize);
			auto& cell = gridMap[{gx_best, gy_best}];
			cell.erase(std::remove(cell.begin(), cell.end(), bestIndex), cell.end());
		}
	}


	for (int i = 0; i < center_contoursselect.size(); i++) {
		//
		if (find(RightCenters.begin(), RightCenters.end(), center_contoursselect[i]) == RightCenters.end()) {
			if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
				center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
				) {
				Labelsofcontours.push_back(-1);
				continue;
			}
			WrongCenters.push_back(center_contoursselect[i]);
			Labelsofcontours.push_back(0);
			WrongCentersIndex.push_back(i);

			//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
		}
		else {
			Labelsofcontours.push_back(1);
		}
	}
	//
	lines.insert(lines.end(), lines_1_sorted.begin(), lines_1_sorted.end());
	lines.insert(lines.end(), lines_2_sorted.begin(), lines_2_sorted.end());
	//
	StandardCenters.clear();
	for (int i = 0; i < pointsGriddings.size(); i++) {
		StandardCenters.push_back(pointsGriddings[i]);
		StandardCenters_labels.push_back(pointsGriddings_labels[i]);
	}


	time19 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【7】计算其他输出信息：拟合圆、内接圆、外切圆、boundingbox、minareaboundingbox
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	if (Ifcountfitcircle) {
		fitcircles.resize(contoursselect.size());
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Point2d pdCenter; double dRadius;
			bool flag = FitCircleWithLeastSquare(contoursselect[i], pdCenter, dRadius);
			if (flag) {
				fitcircles[i] = (InsCircle(pdCenter, dRadius));
			}
			else {
				fitcircles[i] = (InsCircle(0, 0, 0));
			}
		}
	}
	if (Ifcountoutercircle) {
		outercircles.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			outercircles[i] = findMinEnclosingCircle(contoursselect[i]);
		}
	}
	if (Ifcountinnercircle) {
		outercircles.resize(contoursselect.size());
		//
//omp_set_num_threads(4);
//#pragma omp parallel for
		for (int i = 0; i < contoursselect.size(); i++) {
			innercircles[i] = (countmaxcircle(contoursselect[i]));
		}
	}
	if (Ifcountminareaboundingboxes) {
		minareaboundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::RotatedRect rectangle = cv::minAreaRect(contoursselect[i]);
			minareaboundingboxes[i] = InsRectangleAffine(rectangle.center.x, rectangle.center.y, rectangle.size.width, rectangle.size.height, DEG2RAD(rectangle.angle));
		}
	}
	if (Ifcountboundingboxes) {
		boundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Rect rectangle = cv::boundingRect(contoursselect[i]);
			boundingboxes[i] = InsRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height);
		}
	}









	////[zhangyuandebug]绘制最终处理结果
	cv::Mat displayresult;
	cv::cvtColor(inputimage, displayresult, cv::COLOR_GRAY2BGR);
	for (int i = 0; i < lines.size(); i++) {
		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
	}
	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);


	//for (int a = 0; a < StandardCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
	//		to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
	//}


	for (int a = 0; a < RightCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
			to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
	}
	for (int a = 0; a < LossCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
			to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
	}






	time20 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	timegetregionhole = ((double)cv::getTickCount() - startgetregionhole) / cv::getTickFrequency() * 1000;

	return true;
}









//////Methole调试版本（接口保留原接口，但内部赋值 double angleReference_1, double angleReference_2）
//bool InsDetectMETHole::Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
//	int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
//	vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
//	vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
//	vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
//	vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
//	vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
//	vector<InsLine>& lines,
//	int Ifcountfitcircle, vector<InsCircle>& fitcircles,
//	int Ifcountoutercircle, vector<InsCircle>& outercircles,
//	int Ifcountinnercircle, vector<InsCircle>& innercircles,
//	int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
//	int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
//)
//{
//
//
//	double angleReference_1 = DEG2RAD(61);
//	double angleReference_2= DEG2RAD(120);
//
//
//
//	double startgetregionhole = static_cast<double>(cv::getTickCount());
//
//
//	//【0】
//	int height = inputimage.rows;
//	int width = inputimage.cols;
//	//
//	contoursselect.clear();
//	Labelsofcontours.clear();
//	RightCenters.clear();
//	RightCenters_labels.clear();
//	RightCentersIndex.clear();
//	LossCenters.clear();
//	LossCenters_labels.clear();
//	WrongCenters.clear();
//	WrongCentersIndex.clear();
//	StandardCenters.clear();
//	StandardCenters_labels.clear();
//	lines.clear();
//	fitcircles.clear();
//	outercircles.clear();
//	innercircles.clear();
//	//
//	double start = static_cast<double>(cv::getTickCount());
//
//
//	//【1】预处理,分割孔
//	//[1]低阈值提取（认为一定要存在这么低的灰度附近才可能存在孔）
//	cv::Mat imagethresh;
//	cv::threshold(inputimage, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);
//	//
//	//[2]低阈值区附近膨胀一大圈抠图
//	cv::Mat imagethreshdilate;
//	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(radiusreference / 2, radiusreference / 2));
//	//
//
//	time01 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	cv::dilate(imagethresh, imagethreshdilate, kernel);
//	//
//	//
//	cv::Mat imagetest = inputimage;    //.clone()
//	for (int r = 0; r < height; r++) {
//		uchar* imagethreshdilatedata = imagethreshdilate.ptr<uchar>(r);
//		uchar* imagetestdata = imagetest.ptr<uchar>(r);
//		for (int c = 0; c < width; c++) {
//			if (imagethreshdilatedata[c] == 0) {
//				imagetestdata[c] = 255;
//			}
//		}
//	}
//	time02 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[3]高阈值提取（在一定有孔区周围提孔的形状）
//	cv::threshold(imagetest, imagethreshdilate, binarythreshhigh, 255, cv::THRESH_BINARY_INV);
//	vector<Region>connectionsimagethresh_;
//	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethresh_, 0, 0, -1);	//经过面积筛选的region
//
//	time03 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	std::vector<Region> connectionsimagethresh;
//	seletshapeproto(connectionsimagethresh_, imagethresh, connectionsimagethresh);
//	//
//	time04 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//[4]开始union操作，孔区就近合并
//	//孔区域膨胀unionsize
//	if (unionsize > 0) {
//		kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
//		cv::dilate(imagethreshdilate, imagethreshdilate, kernel);
//		//
//		time04_5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//		//膨胀图提region
//		std::vector<Region> connectionsimagethreshdilate;
//		insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
//		//
//		time05 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//		//
//		connectionsimagethreshdilate.erase(
//			std::remove_if(
//				connectionsimagethreshdilate.begin(),
//				connectionsimagethreshdilate.end(),
//				[areathresh](const auto& item) {
//					return item.area < areathresh;
//				}), connectionsimagethreshdilate.end());
//		//
//		time06 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//		//每个膨胀region找到和它有交集的所有孔区，合并为一个孔
//		vector<cv::Rect> Rectangle1s_connectionsimagethreshdilate;
//		countimageboundingboxes(connectionsimagethreshdilate, Rectangle1s_connectionsimagethreshdilate);
//		vector<cv::Rect> Rectangle1s_connectionsimagethresh;
//		countimageboundingboxes(connectionsimagethresh, Rectangle1s_connectionsimagethresh);
//		//
//		time07 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//
//
//		//【测试实现】
//		vector<vector<Region>> regionsselect_temp;
//		//
//		double gridSize = radiusreference * 5;   //1000 // 可设为根据最大 region 尺寸或经验值
//		using GridKey = std::pair<int, int>;
//		std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
//		for (int i = 0; i < Rectangle1s_connectionsimagethresh.size(); ++i) {
//			const cv::Rect& rect = Rectangle1s_connectionsimagethresh[i];
//			int gx = rect.x / gridSize;
//			int gy = rect.y / gridSize;
//			gridMap[{gx, gy}].push_back(i);
//		}
//		// 主循环
//		for (int a = 0; a < connectionsimagethreshdilate.size(); ++a) {
//			vector<Region> regions_now;
//			Region& region = connectionsimagethreshdilate[a];
//			int regionrowstart = region.rowstart;
//			int regionrowend = region.rowend;
//			//
//			const auto& rect_a = Rectangle1s_connectionsimagethreshdilate[a];
//			int gx0 = rect_a.x / gridSize;
//			int gy0 = rect_a.y / gridSize;
//			//
//			// 遍历该区域周围3x3格子
//			for (int dx = -1; dx <= 1; ++dx) {
//				for (int dy = -1; dy <= 1; ++dy) {
//					GridKey key = { gx0 + dx, gy0 + dy };
//					if (gridMap.count(key) == 0) continue;
//					auto& index_list = gridMap[key];
//					for (int i = index_list.size() - 1; i >= 0; --i) {
//						int j = index_list[i];
//						//
//						Region& region2 = connectionsimagethresh[j];
//						int region2rowstart = region2.rowstart;
//						int region2rowend = region2.rowend;
//						//外接矩形无交集直接过
//						if (region2rowstart > regionrowend
//							|| region2rowend < regionrowstart
//							|| Rectangle1s_connectionsimagethreshdilate[a].x>Rectangle1s_connectionsimagethresh[j].x + Rectangle1s_connectionsimagethresh[j].width
//							|| Rectangle1s_connectionsimagethreshdilate[a].x + Rectangle1s_connectionsimagethreshdilate[a].width < Rectangle1s_connectionsimagethresh[j].x
//							) {
//							continue;
//						}
//						//
//						//遍历有交集的行，判断对应行上列有没有交集
//						int flagintersection = 0;
//						for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
//							for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
//								if (r1 == r2) {
//									//开始判断列
//									for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
//										for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
//											if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
//												region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
//												) {
//												flagintersection = 1;
//												break;
//											}
//										}
//										if (flagintersection == 1) {
//											break;
//										}
//									}
//									if (flagintersection == 1) {
//										break;
//									}
//								}
//							}
//							if (flagintersection == 1) {
//								break;
//							}
//						}
//						if (flagintersection == 1) {
//							regions_now.push_back(region2);
//							//
//							index_list.erase(index_list.begin() + i);
//						}
//					}
//				}
//			}
//			//
//			regionsselect_temp.push_back(regions_now);
//		}
//
//		time08 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//		////[5]提取孔的外轮廓和中心坐标
//		cv::Mat contoursselect_temp_mat(height, width, CV_8UC1, cv::Scalar(0));
//		//////[实现1]
//		//vector<vector<cv::Point>> contoursselect_temp;
//		//for (int b = 0; b < regionsselect_temp.size(); b++) {
//		//	vector<cv::Point> contour_temp;
//		//	for (int c = 0; c < regionsselect_temp[b].size();c++) {
//		//		vector<cv::Point> contourb;
//		//		insgetcontoursobject.TransToRegion_Points(regionsselect_temp[b][c], contourb);
//		//		contour_temp.insert(contour_temp.end(), contourb.begin(), contourb.end());
//		//	}
//		//	if (contour_temp.size()>0) {
//		//		contoursselect_temp.push_back(contour_temp);
//		//	}
//		//}
//		//cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
//		////[实现2]
//		for (int b = 0; b < regionsselect_temp.size(); b++) {
//			for (int c = 0; c < regionsselect_temp[b].size(); c++) {
//				insgetcontoursobject.DrawConnection(regionsselect_temp[b][c], contoursselect_temp_mat, 255);
//			}
//			//
//			if (regionsselect_temp[b].size() > 1) {
//				for (int c = 0; c < regionsselect_temp[b].size() - 1; c++) {
//					cv::line(contoursselect_temp_mat, cv::Point(regionsselect_temp[b][c].col_informations.back().back(), regionsselect_temp[b][c].rowend),
//						cv::Point(regionsselect_temp[b][c + 1].col_informations.front().front(), regionsselect_temp[b][c + 1].rowstart),
//						255, 1, 8);
//
//				}
//			}
//		}
//		//
//		cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//		time10 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	}
//	else {
//		TM_ClearComponentLessThanSpecificSize(imagethreshdilate.data, imagethreshdilate.data, imagethreshdilate.cols,
//			imagethreshdilate.rows, imagethreshdilate.step, areathresh);
//		cv::findContours(imagethreshdilate, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//	}
//
//	start = static_cast<double>(cv::getTickCount());
//	//
//	vector<cv::Point2d> center_contoursselect;
//	vector<cv::Point2d> center_contoursselect_confidence;
//	vector<double> contoursselectarea;
//	for (int i = 0; i < contoursselect.size(); i++) {
//		cv::Moments mu = cv::moments(contoursselect[i]);
//		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
//		//
//		contoursselectarea.push_back(cv::contourArea(contoursselect[i]));
//		//
//		if (contoursselectarea.back() > areathresh) {
//			center_contoursselect_confidence.push_back(center_contoursselect.back());
//		}
//	}
//	if (center_contoursselect.size() == 0) {
//		return false;
//	}
//	//
//	time11 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【2】定位网格第一步：提取认为没有疑问一定在网格线上的孔
//	disthrelow = 0;
//	disthrehigh = 10000;
//
//	//
//	RightCenters.clear();
//	LossCenters.clear();
//	WrongCenters.clear();
//	Labelsofcontours.clear();
//	lines.clear();
//
//
//	////【实现1】
//	//vector<vector<int>> mapindexes_arround(center_contoursselect_confidence.size());
//	//vector<vector<int>> mapindexes_near(center_contoursselect_confidence.size());
//	//for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
//	//	for (int j = 0; j < center_contoursselect_confidence.size(); j++) {
//	//		double distance = insmathobject.distancepointpoint(center_contoursselect_confidence[i], center_contoursselect_confidence[j]);
//	//		if (distance >= disthrelow && distance <= disthrehigh) {
//	//			mapindexes_arround[i].push_back(j);
//	//		}
//	//		if (distance < disthrelow && i != j) {
//	//			mapindexes_near[i].push_back(j);
//	//		}
//	//	}
//	//}
//	//time001 = ((double)cv::getTickCount() - start000) / cv::getTickFrequency() * 1000;
//	//start000 = static_cast<double>(cv::getTickCount());
//	////
//	//vector<cv::Point> pointsright;
//	//for (int i = 0; i < mapindexes_arround.size(); i++) {
//	//	//如果当前点不临近任何点，并且它的周围点也不邻近任何点，可以判为正常点
//	//	if (mapindexes_near[i].size() == 0) {
//	//		int flag = 1;
//	//		//for (int j = 0; j < mapindexes_arround[i].size(); j++) {
//	//		//	if (mapindexes_near[mapindexes_arround[i][j]].size() > 0) {
//	//		//		flag == 0;
//	//		//		break;
//	//		//	}
//	//		//}
//	//		if (flag == 1) {
//	//			//DrawCross(displaycolor, center_contoursselect[i], 45, 20, cv::Scalar(0, 255, 0));
//	//			pointsright.push_back(center_contoursselect_confidence[i]);
//	//		}
//	//	}
//	//}
//
//
//	//【实现2】
//	vector<cv::Point> pointsright;
//	for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
//		pointsright.push_back(center_contoursselect_confidence[i]);
//	}
//	std::sort(pointsright.begin(), pointsright.end(), [](const cv::Point& a, const cv::Point& b) {
//		return a.y > b.y;
//		});
//	int pointsrightsize = pointsright.size();
//
//
//
//	time12 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【3】定位网格第二步：迭代拟合初步找线
//	sortPointsByYDifference(pointsright, height / 2);
//	//
//	InsLineSegment Top(cv::Point(0, 0), cv::Point(width, 0));
//	InsLineSegment Bottom(cv::Point(0, height), cv::Point(width, height));
//	InsLineSegment Left(cv::Point(0, 0), cv::Point(0, height));
//	InsLineSegment Right(cv::Point(width, 0), cv::Point(width, height));
//	int pitchsize = 80;
//
//
//
//
//
//	//0402zhangyuantest：提取方向1的线[angleReference_1]
//
//	int index_lines__locate_line1 = 20;
//	{
//		vector<InsLine>lines__locate;
//		vector<double>rmss__locate;
//		//
//		vector<cv::Point> pointsrightcopy = pointsright;
//		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference_1), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
//			angleReference_1), 10, pointsrightcopy);
//		//
//
//
//		for (float angle = RAD2DEG(angleReference_1) - 1.0; angle < RAD2DEG(angleReference_1) + 1.0; angle += 0.05) {
//			//[1]实现1
//			//vector<cv::Point> vpdExceptPoints;
//			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
//			//vector<cv::Point>Centers_fit = pointsrightcopy;
//			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
//			//	for (auto& point : vpdExceptPoints) {
//			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
//			//			Centers_fit.erase(Centers_fit.begin() + i);
//			//		}
//			//	}
//			//}
//			////[2]实现2
//			//vector<cv::Point> vpdExceptPoints;
//			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
//			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
//			//for (int i = 0; i < pointsrightcopy.size(); i++) {
//			//	for (auto& pt : vpdExceptPoints) {
//			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
//			//			isExcluded[i] = true;
//			//			break;
//			//		}
//			//	}
//			//}
//			//std::vector<cv::Point> Centers_fit;
//			//for (int i = 0; i < pointsrightcopy.size(); i++) {
//			//	if (!isExcluded[i]) {
//			//		Centers_fit.push_back(pointsrightcopy[i]);
//			//	}
//			//}
//			////[3]实现3
//			std::vector<cv::Point> Centers_fit;
//			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);
//
//
//			//
//			if (Centers_fit.size() < 10) {
//				lines__locate.push_back(InsLine());
//				rmss__locate.push_back(MaxDouble);
//				continue;
//			}
//			//
//			InsLine line;
//			fitLine2D_i(Centers_fit, line);
//			//计算rms
//			double rmsline = 0;
//			for (int j = 0; j < Centers_fit.size(); j++) {
//				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
//			}
//			rmsline = sqrt(rmsline /= Centers_fit.size());
//			//
//			lines__locate.push_back(line);
//			rmss__locate.push_back(rmsline / Centers_fit.size());
//		}
//		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
//			index_lines__locate_line1 = getAverageMinIndex(rmss__locate);
//		}
//	}
//
//
//	//
//	//[1]找方向1的线[angleReference_1]
//	double angle = DEG2RAD(RAD2DEG(angleReference_1) - 1.0 + 0.05*index_lines__locate_line1);
//	vector<int> flag(pointsright.size(), 1);
//	vector<InsLine> lines_1;
//	InsLine linebase_1;    //最多点合成的一条线
//	int temp = 0;
//	//
//	for (int i = 0; i < pointsrightsize; i++) {
//		if (flag[i] == 0) {
//			continue;
//		}
//		//
//		InsLine line(pointsright[i], angle);
//
//		//动态调整点数阈值,根据当前直线在图像中的线段的长度
//		int length = min(width, height);
//		{
//			int numpoint;
//			double x, y;
//			vector <cv::Point> intersectionpoints;
//			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			//
//			if (intersectionpoints.size() == 2) {
//				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
//			}
//
//		}
//		int numpointsthre = length / pitchsize * 0.5;
//
//
//		//
//		vector<cv::Point2d> points = { pointsright[i] };
//		vector<int> pointsindexes = { i };
//		//20250424zy
//		//int pointsbacky = 0;
//		for (int j = 0; j < pointsrightsize; j++) {
//			if (flag[j] == 0) {    //|| abs(pointsright[j].y- pointsbacky)<pitchsize*0.5
//				continue;
//			}
//			//
//			double lineX, lineY;
//			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
//			if (distance < pitchsize*0.3 && i != j) {
//				points.push_back(pointsright[j]);
//				pointsindexes.push_back(j);
//				//
//				//pointsbacky = pointsright[j].y;
//				//
//				if (points.size() > 5) {            // && points.size() % 5==1
//					fitLine2D(points, line);
//				}
//			}
//		}
//		//计算rms
//		double rmsline = 0;
//		for (int j = 0; j < points.size(); j++) {
//			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
//		}
//		rmsline = sqrt(rmsline /= points.size());
//		//
//		if (points.size() > numpointsthre && rmsline < 15) {                //  && rmsline < 15
//			for (int a = 0; a < pointsindexes.size(); a++) {
//				flag[pointsindexes[a]] = 0;
//			}
//			//
//			lines_1.push_back(line);
//			//
//			if (points.size() > temp) {
//				temp = points.size();
//				linebase_1 = line;
//			}
//		}
//	}
//	////[实现1]
//	//for (int i = lines_1.size() - 1; i >= 0; i--) {
//	//	InsLine line = lines_1[i];
//	//	double angle = linebase_1.angle;
//	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
//	//		lines_1.erase(lines_1.begin() + i);
//	//	}
//	//}
//	////[实现2]
//	double angle_base1 = linebase_1.angle;
//	auto is_outlier1 = [angle_base1](const InsLine& line) {
//		double diff = fabs(angle_base1 - line.angle);
//		return diff > DEG2RAD(0.5) && fabs(angle_base1 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base1 - CV_PI - line.angle) > DEG2RAD(0.5);
//	};
//	lines_1.erase(std::remove_if(lines_1.begin(), lines_1.end(), is_outlier1), lines_1.end());
//	//
//	if (lines_1.size() == 0) {
//		return false;
//	}
//	//[2]找方向2的线
//	//0402zhangyuantest：提取方向2的线[angleReference_2]
//	int index_lines__locate_line2 = 20;
//	{
//		vector<InsLine>lines__locate;
//		vector<double>rmss__locate;
//		//
//		vector<cv::Point> pointsrightcopy = pointsright;
//		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference_2), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
//			angleReference_2), 10, pointsrightcopy);
//		//
//		for (float angle = RAD2DEG(angleReference_2) - 1.0; angle < RAD2DEG(angleReference_2) + 1.0; angle += 0.05) {
//			/////[1]实现1
//			//vector<cv::Point> vpdExceptPoints;
//			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
//			//	angle, 0.03);
//			//vector<cv::Point>Centers_fit = pointsrightcopy;
//			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
//			//	for (auto& point : vpdExceptPoints) {
//			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
//			//			Centers_fit.erase(Centers_fit.begin() + i);
//			//		}
//			//	}
//			//}
//			////[2]实现2
//			//vector<cv::Point> vpdExceptPoints;
//			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
//			//	angle, 0.03);
//			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
//			//for (int i = 0; i < pointsrightcopy.size(); i++) {
//			//	for (auto& pt : vpdExceptPoints) {
//			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
//			//			isExcluded[i] = true;
//			//			break;
//			//		}
//			//	}
//			//}
//			//std::vector<cv::Point> Centers_fit;
//			//for (int i = 0; i < pointsrightcopy.size(); i++) {
//			//	if (!isExcluded[i]) {
//			//		Centers_fit.push_back(pointsrightcopy[i]);
//			//	}
//			//}
//			////[3]实现3
//			std::vector<cv::Point> Centers_fit;
//			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);
//
//
//
//
//			//
//			if (Centers_fit.size() < 10) {
//				lines__locate.push_back(InsLine());
//				rmss__locate.push_back(MaxDouble);
//				continue;
//			}
//			//
//			InsLine line;
//			fitLine2D_i(Centers_fit, line);
//			//计算rms
//			double rmsline = 0;
//			for (int j = 0; j < Centers_fit.size(); j++) {
//				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
//			}
//			rmsline = sqrt(rmsline /= Centers_fit.size());
//			//
//			lines__locate.push_back(line);
//			rmss__locate.push_back(rmsline / Centers_fit.size());
//		}
//		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
//			index_lines__locate_line2 = getAverageMinIndex(rmss__locate);
//		}
//	}
//	angle = DEG2RAD(RAD2DEG(angleReference_2) - 1.0 + 0.05*index_lines__locate_line2);;
//	vector<int> flag2(pointsright.size(), 1);
//	vector<InsLine> lines_2;
//	InsLine linebase_2;    //最多点合成的一条线
//	temp = 0;
//	//
//	for (int i = 0; i < pointsrightsize; i++) {
//		if (flag2[i] == 0) {
//			continue;
//		}
//		//
//		InsLine line(pointsright[i], angle);
//		int length = min(width, height);
//		{
//			int numpoint;
//			double x, y;
//			vector <cv::Point> intersectionpoints;
//			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
//			if (numpoint > 0) {
//				intersectionpoints.emplace_back(x, y);
//			}
//			//
//			if (intersectionpoints.size() == 2) {
//				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
//			}
//
//		}
//
//		//动态调整点数阈值
//		int numpointsthre = length / pitchsize * 0.5;
//		//
//		vector<cv::Point2d> points = { pointsright[i] };
//		vector<int> pointsindexes = { i };
//		for (int j = 0; j < pointsrightsize; j++) {
//			if (flag2[j] == 0) {
//				continue;
//			}
//			//
//			double lineX, lineY;
//			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
//			if (distance < pitchsize*0.3 && i != j) {
//				points.push_back(pointsright[j]);
//				pointsindexes.push_back(j);
//				//
//				if (points.size() > 5) {
//					fitLine2D(points, line);
//				}
//			}
//		}
//		//计算rms
//		double rmsline = 0;
//		for (int j = 0; j < points.size(); j++) {
//			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
//		}
//		rmsline = sqrt(rmsline /= points.size());
//		//
//		if (points.size() > numpointsthre && rmsline < 15) {     // && rmsline < 25
//			//
//			for (int a = 0; a < pointsindexes.size(); a++) {
//				flag2[pointsindexes[a]] = 0;
//			}
//			///
//			lines_2.push_back(line);
//			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
//			//
//			if (points.size() > temp) {
//				temp = points.size();
//				linebase_2 = line;
//			}
//		}
//	}
//	//////[实现1]
//	//for (int i = lines_2.size() - 1; i >= 0; i--) {
//	//	InsLine line = lines_2[i];
//	//	double angle = linebase_2.angle;
//	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
//	//		lines_2.erase(lines_2.begin() + i);
//	//	}
//	//}
//	////[实现2]
//	double angle_base2 = linebase_2.angle;
//	auto is_outlier2 = [angle_base2](const InsLine& line) {
//		double diff = fabs(angle_base2 - line.angle);
//		return diff > DEG2RAD(0.5) && fabs(angle_base2 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base2 - CV_PI - line.angle) > DEG2RAD(0.5);
//	};
//	lines_2.erase(std::remove_if(lines_2.begin(), lines_2.end(), is_outlier2), lines_2.end());
//	//
//	if (lines_2.size() == 0) {
//		return false;
//	}
//
//	///////////////////////[zhangyuandebug]
//	//cv::Mat displaycolorlinetemp;
//	//cv::cvtColor(inputimage, displaycolorlinetemp, cv::COLOR_BayerGR2BGR);
//	//for (int i = 0; i < lines_1.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 0, 255));
//	//}
//	//for (int i = 0; i < lines_2.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0, 0, 255));
//	//}
//	//DrawLineIns_color(displaycolorlinetemp, linebase_1, cv::Scalar(0, 0, 255));
//	//DrawLineIns_color(displaycolorlinetemp, linebase_2, cv::Scalar(0, 0, 255));
//	//DrawCrosses_i(displaycolorlinetemp, pointsright,45,20, cv::Scalar(0, 0, 255),2);
//
//
//
//
//	time13 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//	////【4】定位网格第三步：整理线，包括去掉多余、补齐缺失、补齐首尾、排序
//	//【4.1】直线排序
//	//方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline1_;
//	vector<InsLine> lines_1_sorted_;
//	//
//	for (int i = 0; i < lines_1.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_1[i], linebase_2, nump, x, y, angletemp);
//		//
//		lines_1_sorted_.push_back(lines_1[i]);
//		intersectionpointsline1_.emplace_back(x, y);
//	}
//	//
//	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline1_, lines_1_sorted_);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline1_, lines_1_sorted_);
//	}
//	//
//	if (lines_1_sorted_.size() == 0) {
//		return false;
//	}
//	//方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline2_;
//	vector<InsLine> lines_2_sorted_;
//	vector<int> lines_2_sorted_label_;
//	//
//	for (int i = 0; i < lines_2.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_2[i], linebase_1, nump, x, y, angletemp);
//		//
//		lines_2_sorted_.push_back(lines_2[i]);
//		intersectionpointsline2_.emplace_back(x, y);
//	}
//	//
//	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline2_, lines_2_sorted_);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline2_, lines_2_sorted_);
//	}
//	//
//	if (lines_2_sorted_.size() == 0) {
//		return false;
//	}
//	//
//	lines_1 = lines_1_sorted_;
//	lines_2 = lines_2_sorted_;
//
//
//
//
//
//
//
//	time14 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【4.2】计算每条直线与图像边缘交集的线段
//	vector<InsLineSegment> linesegment_1;
//	vector<InsLineSegment> linesegment_2;
//	for (int i = 0; i < lines_1.size(); i++) {
//		int numpoint;
//		double x, y;
//		vector <cv::Point> intersectionpoints;
//		insmathobject.IntersectSegmentLine(Top, lines_1[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Bottom, lines_1[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Left, lines_1[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Right, lines_1[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		//
//		if (intersectionpoints.size() == 2) {
//			linesegment_1.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
//		}
//		else {
//			linesegment_1.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
//		}
//	}
//	for (int i = 0; i < lines_2.size(); i++) {
//		int numpoint;
//		double x, y;
//		vector <cv::Point> intersectionpoints;
//		insmathobject.IntersectSegmentLine(Top, lines_2[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Bottom, lines_2[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Left, lines_2[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		insmathobject.IntersectSegmentLine(Right, lines_2[i], numpoint, x, y);
//		if (numpoint > 0) {
//			intersectionpoints.emplace_back(x, y);
//		}
//		//
//		if (intersectionpoints.size() == 2) {
//			linesegment_2.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
//		}
//		else {
//			linesegment_2.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
//		}
//	}
//
//
//
//
//
//
//
//
//
//	time15 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//
//
//	//【4.3】校正line1
//	for (int i = 0; i < lines_1.size(); i++) {
//		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);
//
//	}
//	//
//	vector<int> indexerase;
//	for (int i = lines_1.size() - 2; i >= 1; i--) {
//		//
//		int numPoints;
//		double x, y;
//		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
//		if (numPoints > 0) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
//		if (numPoints > 0) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//		//
//		double distance_start = insmathobject.distancepointline(linesegment_1[i - 1].start.x, linesegment_1[i - 1].start.y, InsLine(lines_1[i]));
//		double distance_end = insmathobject.distancepointline(linesegment_1[i - 1].end.x, linesegment_1[i - 1].end.y, InsLine(lines_1[i]));
//		if (abs(distance_start - distance_end) > pitchsize*0.3) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//	}
//	std::sort(indexerase.begin(), indexerase.end());
//	auto last__1 = std::unique(indexerase.begin(), indexerase.end());
//	indexerase.erase(last__1, indexerase.end());
//	std::reverse(indexerase.begin(), indexerase.end());
//	//
//	for (int i = 0; i < indexerase.size(); i++) {
//		////zhangyuantest
//		//DrawLineIns_color(displaycolorlinetemp, lines_1[indexerase[i]], cv::Scalar(0, 255, 0));
//		lines_1.erase(lines_1.begin() + indexerase[i]);
//	}
//	//
//	vector<float> lines_1_sorted_rads;
//	for (int i = 0; i < lines_1.size(); i++) {
//		lines_1_sorted_rads.push_back(lines_1[i].angle);
//	}
//	float middlelines_1_sorted_rads = computeMedian(lines_1_sorted_rads);
//	linebase_1.angle = middlelines_1_sorted_rads;
//	//【4.4】校正line2
//	for (int i = 0; i < lines_2.size(); i++) {
//		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);
//
//	}
//	//
//	indexerase.clear();
//	for (int i = lines_2.size() - 2; i >= 1; i--) {
//		//
//		int numPoints;
//		double x, y;
//		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
//		if (numPoints > 0) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
//		if (numPoints > 0) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//		//
//		double distance_start = insmathobject.distancepointline(linesegment_2[i - 1].start.x, linesegment_2[i - 1].start.y, InsLine(lines_2[i]));
//		double distance_end = insmathobject.distancepointline(linesegment_2[i - 1].end.x, linesegment_2[i - 1].end.y, InsLine(lines_2[i]));
//		if (abs(distance_start - distance_end) > pitchsize*0.3) {
//			indexerase.push_back(i - 1);
//			indexerase.push_back(i);
//			continue;
//		}
//	}
//	//
//	std::sort(indexerase.begin(), indexerase.end());
//	auto last__2 = std::unique(indexerase.begin(), indexerase.end());
//	indexerase.erase(last__2, indexerase.end());
//	std::reverse(indexerase.begin(), indexerase.end());
//	for (int i = 0; i < indexerase.size(); i++) {
//		lines_2.erase(lines_2.begin() + indexerase[i]);
//	}
//	//
//	vector<float> lines_2_sorted_rads;
//	for (int i = 0; i < lines_2.size(); i++) {
//		lines_2_sorted_rads.push_back(lines_2[i].angle);
//	}
//	float middlelines_2_sorted_rads = computeMedian(lines_2_sorted_rads);
//	linebase_2.angle = middlelines_2_sorted_rads;
//
//
//
//
//
//
//	//////[zhangyuandebug]
//	//for (int i = 0; i < lines_1.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 255, 0));
//	//}
//	//for (int i = 0; i < lines_2.size(); i++) {
//	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0,255,0));
//	//}
//
//
//
//
//	//
//	//[1]整理方向1的线
//	//计算每条line1和linebase_2的交点
//	vector<cv::Point2d> pointprojection1;
//	for (int i = 0; i < lines_1.size(); i++) {
//		int numPoints; double x, y; double angle;
//		insmathobject.IntersectLineLine(lines_1[i], linebase_2, numPoints, x, y, angle);
//		pointprojection1.emplace_back(x, y);
//		//
//		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);
//	}
//	//整理方向1的线
//	lines_1 = processPoints(pointsright, pointprojection1, lines_1, 25, 150, 150, linebase_1.angle);
//	//
//	if (lines_1.size() == 0) {
//		return false;
//	}
//	//
//	//[2]整理方向2的线
//	//计算每条line1和它的交点
//	vector<cv::Point2d> pointprojection2;
//	for (int i = 0; i < lines_2.size(); i++) {
//		int numPoints; double x, y; double angle;
//		insmathobject.IntersectLineLine(lines_2[i], linebase_1, numPoints, x, y, angle);
//		pointprojection2.emplace_back(x, y);
//		//
//		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);
//
//	}
//	////整理方向2的线
//	lines_2 = processPoints(pointsright, pointprojection2, lines_2, 25, 150, 150, linebase_2.angle);
//	//
//	if (lines_2.size() == 0) {
//		return false;
//	}
//
//
//
//
//
//
//
//
//
//	time16 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//
//
//	//
//	//[3]线路排序并给单独标号
//	vector<int> indexvalid_lines1;
//	vector<int> indexvalid_lines2;
//	//[3-1]去除方向1中不在图像内部的线
//	for (int i = 0; i < lines_1.size(); i++) {
//		for (int j = 0; j < lines_2.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1[i], lines_2[j], nump, x, y, angletemp);
//			if (x >= bordershieldsize && y >= bordershieldsize &&
//				x <= width - bordershieldsize && y <= height - bordershieldsize) {
//				indexvalid_lines1.push_back(i);
//				break;
//			}
//		}
//	}
//	std::sort(indexvalid_lines1.begin(), indexvalid_lines1.end());
//	auto last = std::unique(indexvalid_lines1.begin(), indexvalid_lines1.end());
//	indexvalid_lines1.erase(last, indexvalid_lines1.end());
//	//[3-2]去除方向2中不在图像内部的线
//	for (int i = 0; i < lines_2.size(); i++) {
//		for (int j = 0; j < lines_1.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_2[i], lines_1[j], nump, x, y, angletemp);
//			if (x >= bordershieldsize && y >= bordershieldsize &&
//				x <= width - bordershieldsize && y <= height - bordershieldsize) {
//				indexvalid_lines2.push_back(i);
//				break;
//			}
//		}
//	}
//	std::sort(indexvalid_lines2.begin(), indexvalid_lines2.end());
//	last = std::unique(indexvalid_lines2.begin(), indexvalid_lines2.end());
//	indexvalid_lines2.erase(last, indexvalid_lines2.end());
//
//
//
//	//[3-3]方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline1;
//	vector<InsLine> lines_1_sorted;
//	//
//	for (int i = 0; i < indexvalid_lines1.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_1[indexvalid_lines1[i]], linebase_2, nump, x, y, angletemp);
//		//
//		lines_1_sorted.push_back(lines_1[indexvalid_lines1[i]]);
//		intersectionpointsline1.emplace_back(x, y);
//	}
//	//
//	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline1, lines_1_sorted);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline1, lines_1_sorted);
//	}
//	//
//	if (lines_1_sorted.size() == 0) {
//		return false;
//	}
//	//
//	//[3-4]方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
//	vector<cv::Point2d> intersectionpointsline2;
//	vector<InsLine> lines_2_sorted;
//	vector<int> lines_2_sorted_label;
//	//
//	for (int i = 0; i < indexvalid_lines2.size(); i++) {
//		int nump; double x; double y; double angletemp;
//		insmathobject.IntersectLineLine(lines_2[indexvalid_lines2[i]], linebase_1, nump, x, y, angletemp);
//		//
//		lines_2_sorted.push_back(lines_2[indexvalid_lines2[i]]);
//		intersectionpointsline2.emplace_back(x, y);
//	}
//	//
//	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
//		sortPointsAndLinesByY(intersectionpointsline2, lines_2_sorted);
//	}
//	else {
//		sortPointsAndLinesByX(intersectionpointsline2, lines_2_sorted);
//	}
//	//
//	if (lines_2_sorted.size() == 0) {
//		return false;
//	}
//	//
//
//
//
//
//
//
//
//
//
//
//
//
//
//	time17 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//
//
//
//
//
//
//	//【5】计算网格交点，并给出每个点的标号
//	//[1]计算linesort1_baselabel和linesort2_baselabel
//	int linesort1_baselabel = -1;
//	for (int i = 0; i < lines_1_sorted.size(); i++) {
//		if (linesort1_baselabel != -1) {
//			break;
//		}
//		//
//		int pointsnums = 0;
//		for (int j = 0; j < lines_2_sorted.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			else {
//				pointsnums++;
//			}
//		}
//		if (pointsnums > 5) {
//			linesort1_baselabel = i;
//		}
//	}
//	//[2]
//	int linesort2_baselabel = -1;
//	for (int i = 0; i < lines_2_sorted.size(); i++) {
//		if (linesort2_baselabel != -1) {
//			break;
//		}
//		//
//		int pointsnums = 0;
//		for (int j = 0; j < lines_1_sorted.size(); j++) {
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_2_sorted[i], lines_1_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			else {
//				pointsnums++;
//			}
//		}
//		if (pointsnums > 5) {
//			linesort2_baselabel = i;
//		}
//	}
//	//[3]异常角度的线矫正
//	double anglemin_lines_1_sorted = 0;
//	for (int j = 1; j < lines_1_sorted.size() - 1; j++) {
//		if (abs(lines_1_sorted[j].angle - 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
//			abs(lines_1_sorted[j - 1].angle - lines_1_sorted[j + 1].angle) < DEG2RAD(0.2)) {
//			lines_1_sorted[j].angle = 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle);
//			//线路
//			int nump; double angletemp;
//			double x1, y1, x2, y2;
//			insmathobject.IntersectLineLine(lines_1_sorted[j - 1], linebase_2, nump, x1, y1, angletemp);
//			insmathobject.IntersectLineLine(lines_1_sorted[j + 1], linebase_2, nump, x2, y2, angletemp);
//			lines_1_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_1_sorted[j].angle);
//		}
//	}
//	//
//	double anglemin_lines_2_sorted = 0;
//	for (int j = 0; j < lines_2_sorted.size(); j++) {
//		if (abs(lines_2_sorted[j].angle - 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
//			abs(lines_2_sorted[j - 1].angle - lines_2_sorted[j + 1].angle) < DEG2RAD(0.2)) {
//			lines_2_sorted[j].angle = 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle);
//			//线路
//			int nump; double angletemp;
//			double x1, y1, x2, y2;
//			insmathobject.IntersectLineLine(lines_2_sorted[j - 1], linebase_1, nump, x1, y1, angletemp);
//			insmathobject.IntersectLineLine(lines_2_sorted[j + 1], linebase_1, nump, x2, y2, angletemp);
//			lines_2_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_2_sorted[j].angle);
//		}
//	}
//	//[4]计算网格交点
//	vector<cv::Point2d> pointsGriddings;
//	vector<cv::Vec2i> pointsGriddings_labels;
//	for (int i = 0; i < lines_1_sorted.size(); i++) {
//		for (int j = 0; j < lines_2_sorted.size(); j++) {
//			//
//			int nump; double x; double y; double angletemp;
//			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
//			//
//			if (x<bordershieldsize || y < bordershieldsize ||
//				x > width - bordershieldsize || y >height - bordershieldsize) {
//				continue;
//			}
//			//
//			pointsGriddings.emplace_back(x, y);
//			pointsGriddings_labels.push_back({ i - linesort1_baselabel,j - linesort2_baselabel });
//		}
//	}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//	time18 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//	//【6】整理处理结果，包括缺失、多余、正确
//	int contoursselectsize = contoursselect.size();
//
//	////////////【原始实现】
//	//vector<int> indexscontoursselect(contoursselectsize);
//	//std::iota(indexscontoursselect.begin(), indexscontoursselect.end(), 0);
//	//int indexscontoursselectsize = indexscontoursselect.size();
//	//vector<int> distsallow_indexes;
//	//vector<double> dists;
//	//vector<double>distsallow_areas;
//	//for (int i = 0; i < pointsGriddings.size(); i++) {
//	//	distsallow_indexes.clear();
//	//	dists.clear();
//	//    distsallow_areas.clear();
//	//	//
//	//	double pointsGriddingsix = pointsGriddings[i].x;
//	//	double pointsGriddingsiy = pointsGriddings[i].y;
//	//	//
//	//	for (int j = 0; j < indexscontoursselectsize; j++) {
//	//		//
//	//		if (abs(pointsGriddingsix - center_contoursselect[indexscontoursselect[j]].x) > resultacceptrange ||
//	//			abs(pointsGriddingsiy - center_contoursselect[indexscontoursselect[j]].y) > resultacceptrange) {
//	//			continue;
//	//		}
//	//		//
//	//		double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[indexscontoursselect[j]]);
//	//		//
//	//		if (dist <= resultacceptrange) {
//	//			distsallow_indexes.push_back(j);
//	//			dists.push_back(dist);
//	//			distsallow_areas.push_back(contoursselectarea[indexscontoursselect[j]]);
//	//		}
//	//	}
//	//	//
//	//	if (distsallow_indexes.size() == 0) {
//	//		//丢点
//	//		LossCenters.emplace_back(pointsGriddingsix, pointsGriddingsiy);
//	//		LossCenters_labels.push_back(pointsGriddings_labels[i]);
//	//	}
//	//	else {
//	//		//正常点
//	//		int index = distsallow_indexes[max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin()];
//	//		RightCenters.push_back(center_contoursselect[indexscontoursselect[index]]);
//	//		RightCenters_labels.push_back(pointsGriddings_labels[i]);
//	//		RightCentersIndex.push_back(indexscontoursselect[index]);
//	//		//
//	//		indexscontoursselect.erase(indexscontoursselect.begin()+ index);
//	//		indexscontoursselectsize--;
//	//	}
//	//}
//
//
//
//
//
//	////////////【测试实现】
//	double gridSize = resultacceptrange * 3;     //1000           // 或者用 resultacceptrange 也可以
//	using GridKey = std::pair<int, int>;
//	std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
//	// 构建 spatial grid map
//	for (int i = 0; i < center_contoursselect.size(); ++i) {
//		int gx = static_cast<int>(center_contoursselect[i].x / gridSize);
//		int gy = static_cast<int>(center_contoursselect[i].y / gridSize);
//		gridMap[{gx, gy}].push_back(i);
//	}
//	for (int i = 0; i < pointsGriddings.size(); i++) {
//		std::vector<int> distsallow_indexes;
//		std::vector<double> dists;
//		std::vector<double> distsallow_areas;
//
//		double px = pointsGriddings[i].x;
//		double py = pointsGriddings[i].y;
//		int gx = static_cast<int>(px / gridSize);
//		int gy = static_cast<int>(py / gridSize);
//
//		// 遍历 3x3 邻域格子
//		for (int dx = -1; dx <= 1; ++dx) {
//			for (int dy = -1; dy <= 1; ++dy) {
//				GridKey key = { gx + dx, gy + dy };
//				if (gridMap.count(key) == 0) continue;
//
//				const std::vector<int>& candidates = gridMap[key];
//				for (int j : candidates) {
//					if (std::abs(px - center_contoursselect[j].x) > resultacceptrange ||
//						std::abs(py - center_contoursselect[j].y) > resultacceptrange)
//						continue;
//
//					double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
//					if (dist <= resultacceptrange) {
//						distsallow_indexes.push_back(j);
//						dists.push_back(dist);
//						distsallow_areas.push_back(contoursselectarea[j]);
//					}
//				}
//			}
//		}
//
//		if (distsallow_indexes.empty()) {
//			LossCenters.emplace_back(px, py);
//			LossCenters_labels.push_back(pointsGriddings_labels[i]);
//		}
//		else {
//			int bestIndexInVec = std::max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin();
//			int bestIndex = distsallow_indexes[bestIndexInVec];
//
//			RightCenters.push_back(center_contoursselect[bestIndex]);
//			RightCenters_labels.push_back(pointsGriddings_labels[i]);
//			RightCentersIndex.push_back(bestIndex);
//
//			// 从 gridMap 中删除该元素，防止重复使用
//			int gx_best = static_cast<int>(center_contoursselect[bestIndex].x / gridSize);
//			int gy_best = static_cast<int>(center_contoursselect[bestIndex].y / gridSize);
//			auto& cell = gridMap[{gx_best, gy_best}];
//			cell.erase(std::remove(cell.begin(), cell.end(), bestIndex), cell.end());
//		}
//	}
//
//
//	for (int i = 0; i < center_contoursselect.size(); i++) {
//		//
//		if (find(RightCenters.begin(), RightCenters.end(), center_contoursselect[i]) == RightCenters.end()) {
//			if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
//				center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
//				) {
//				Labelsofcontours.push_back(-1);
//				continue;
//			}
//			WrongCenters.push_back(center_contoursselect[i]);
//			Labelsofcontours.push_back(0);
//			WrongCentersIndex.push_back(i);
//
//			//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
//		}
//		else {
//			Labelsofcontours.push_back(1);
//		}
//	}
//	//
//	lines.insert(lines.end(), lines_1_sorted.begin(), lines_1_sorted.end());
//	lines.insert(lines.end(), lines_2_sorted.begin(), lines_2_sorted.end());
//	//
//	StandardCenters.clear();
//	for (int i = 0; i < pointsGriddings.size(); i++) {
//		StandardCenters.push_back(pointsGriddings[i]);
//		StandardCenters_labels.push_back(pointsGriddings_labels[i]);
//	}
//
//
//	time19 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【7】计算其他输出信息：拟合圆、内接圆、外切圆、boundingbox、minareaboundingbox
//	fitcircles.clear();
//	outercircles.clear();
//	innercircles.clear();
//	if (Ifcountfitcircle) {
//		fitcircles.resize(contoursselect.size());
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::Point2d pdCenter; double dRadius;
//			bool flag = FitCircleWithLeastSquare(contoursselect[i], pdCenter, dRadius);
//			if (flag) {
//				fitcircles[i] = (InsCircle(pdCenter, dRadius));
//			}
//			else {
//				fitcircles[i] = (InsCircle(0, 0, 0));
//			}
//		}
//	}
//	if (Ifcountoutercircle) {
//		outercircles.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			outercircles[i] = findMinEnclosingCircle(contoursselect[i]);
//		}
//	}
//	if (Ifcountinnercircle) {
//		outercircles.resize(contoursselect.size());
//		//
////omp_set_num_threads(4);
////#pragma omp parallel for
//		for (int i = 0; i < contoursselect.size(); i++) {
//			innercircles[i] = (countmaxcircle(contoursselect[i]));
//		}
//	}
//	if (Ifcountminareaboundingboxes) {
//		minareaboundingboxes.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::RotatedRect rectangle = cv::minAreaRect(contoursselect[i]);
//			minareaboundingboxes[i] = InsRectangleAffine(rectangle.center.x, rectangle.center.y, rectangle.size.width, rectangle.size.height, DEG2RAD(rectangle.angle));
//		}
//	}
//	if (Ifcountboundingboxes) {
//		boundingboxes.resize(contoursselect.size());
//		//
//		for (int i = 0; i < contoursselect.size(); i++) {
//			cv::Rect rectangle = cv::boundingRect(contoursselect[i]);
//			boundingboxes[i] = InsRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height);
//		}
//	}
//
//
//
//
//
//
//
//
//
//	////[zhangyuandebug]绘制最终处理结果
//	cv::Mat displayresult;
//	cv::cvtColor(inputimage, displayresult, cv::COLOR_GRAY2BGR);
//	for (int i = 0; i < lines.size(); i++) {
//		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
//	}
//	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
//	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
//	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
//
//
//	//for (int a = 0; a < StandardCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
//	//		to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
//	//}
//
//
//	for (int a = 0; a < RightCenters.size(); a++) {
//		cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
//			to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
//			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
//	}
//	for (int a = 0; a < LossCenters.size(); a++) {
//		cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
//			to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
//			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
//	}
//
//
//
//
//
//
//	time20 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//	timegetregionhole = ((double)cv::getTickCount() - startgetregionhole) / cv::getTickFrequency() * 1000;
//
//	return true;
//}












////Metmold测试版本
bool InsDetectMETHole::Run_union_metmold(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
	int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
	vector<vector<cv::Point>>& contoursselect, vector<vector<cv::Point>>& contoursselect_inner, vector<int>& Labelsofcontours,
	vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
	vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
	vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
	vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
	vector<InsLine>& lines,
	int Ifcountfitcircle, vector<InsCircle>& fitcircles,
	int Ifcountoutercircle, vector<InsCircle>& outercircles,
	int Ifcountinnercircle, vector<InsCircle>& innercircles,
	int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
	int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
)
{
	double startgetregionhole = static_cast<double>(cv::getTickCount());


	//【0】
	int height = inputimage.rows;
	int width = inputimage.cols;
	//
	contoursselect.clear();
	Labelsofcontours.clear();
	RightCenters.clear();
	RightCenters_labels.clear();
	RightCentersIndex.clear();
	LossCenters.clear();
	LossCenters_labels.clear();
	WrongCenters.clear();
	WrongCentersIndex.clear();
	StandardCenters.clear();
	StandardCenters_labels.clear();
	lines.clear();
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	//
	double start = static_cast<double>(cv::getTickCount());


	//【1】预处理,分割孔
	//[1]低阈值提取（认为一定要存在这么低的灰度附近才可能存在孔）
	cv::Mat imagethresh;
	cv::threshold(inputimage, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);
	TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
		imagethresh.rows, imagethresh.step, areathresh);
	//
	//【3】提取连通域
	vector<Region>connectionsimage_dark;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethresh, connectionsimage_dark, 0, 0, -1);



	//【4】合并完的连通域做内圆分析
	//注意：这里要保证外轮廓和内轮廓都能一一对应
	contoursselect_inner.clear();
	for (int i = 0; i < connectionsimage_dark.size(); i++) {
		//在这里对面积等条件做一些筛选
		if (connectionsimage_dark[i].area < 500 ) {
			//|| connectionsimage_dark[i].area > 2000
			continue;
		}
		//连通域转轮廓
		vector<vector<cv::Point>> contours_t;
		int offset_x = 0, offset_y = 0;
		insgetcontoursobject.GetContourByRegion(connectionsimage_dark[i], contours_t, offset_x, offset_y);
		//
		contoursselect.push_back(contours_t[0]);
		//
		int maxarea = 0;
		int maxareaindex = -1;
		for (int j = 1; j < contours_t.size(); j++) {
			if (cv::contourArea(contours_t[j])> maxarea) {
				maxarea = cv::contourArea(contours_t[j]);
				maxareaindex = j;
			}
		}
		//
		if (maxareaindex == -1 || maxarea < 20) {
			//没有内圆，直接跳过
			contoursselect_inner.push_back({});
		}
		else {
			//
			contoursselect_inner.push_back(contours_t[maxareaindex]);
		}
	}






	//
	start = static_cast<double>(cv::getTickCount());
	//
	vector<cv::Point2d> center_contoursselect;
	vector<cv::Point2d> center_contoursselect_confidence;
	vector<double> contoursselectarea;
	for (int i = 0; i < contoursselect.size(); i++) {
		cv::Moments mu = cv::moments(contoursselect[i]);
		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
		//
		contoursselectarea.push_back(cv::contourArea(contoursselect[i]));
		//
		if (contoursselectarea.back() > areathresh) {
			center_contoursselect_confidence.push_back(center_contoursselect.back());
		}
	}
	if (center_contoursselect.size() == 0) {
		return false;
	}
	//
	time11 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【2】定位网格第一步：提取认为没有疑问一定在网格线上的孔
	disthrelow = 0;
	disthrehigh = 10000;

	//
	RightCenters.clear();
	LossCenters.clear();
	WrongCenters.clear();
	Labelsofcontours.clear();
	lines.clear();


	////【实现1】
	//vector<vector<int>> mapindexes_arround(center_contoursselect_confidence.size());
	//vector<vector<int>> mapindexes_near(center_contoursselect_confidence.size());
	//for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
	//	for (int j = 0; j < center_contoursselect_confidence.size(); j++) {
	//		double distance = insmathobject.distancepointpoint(center_contoursselect_confidence[i], center_contoursselect_confidence[j]);
	//		if (distance >= disthrelow && distance <= disthrehigh) {
	//			mapindexes_arround[i].push_back(j);
	//		}
	//		if (distance < disthrelow && i != j) {
	//			mapindexes_near[i].push_back(j);
	//		}
	//	}
	//}
	//time001 = ((double)cv::getTickCount() - start000) / cv::getTickFrequency() * 1000;
	//start000 = static_cast<double>(cv::getTickCount());
	////
	//vector<cv::Point> pointsright;
	//for (int i = 0; i < mapindexes_arround.size(); i++) {
	//	//如果当前点不临近任何点，并且它的周围点也不邻近任何点，可以判为正常点
	//	if (mapindexes_near[i].size() == 0) {
	//		int flag = 1;
	//		//for (int j = 0; j < mapindexes_arround[i].size(); j++) {
	//		//	if (mapindexes_near[mapindexes_arround[i][j]].size() > 0) {
	//		//		flag == 0;
	//		//		break;
	//		//	}
	//		//}
	//		if (flag == 1) {
	//			//DrawCross(displaycolor, center_contoursselect[i], 45, 20, cv::Scalar(0, 255, 0));
	//			pointsright.push_back(center_contoursselect_confidence[i]);
	//		}
	//	}
	//}


	//【实现2】
	vector<cv::Point> pointsright;
	for (int i = 0; i < center_contoursselect_confidence.size(); i++) {
		pointsright.push_back(center_contoursselect_confidence[i]);
	}
	std::sort(pointsright.begin(), pointsright.end(), [](const cv::Point& a, const cv::Point& b) {
		return a.y > b.y;
		});
	int pointsrightsize = pointsright.size();



	time12 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【3】定位网格第二步：迭代拟合初步找线
	sortPointsByYDifference(pointsright, height / 2);
	//
	InsLineSegment Top(cv::Point(0, 0), cv::Point(width, 0));
	InsLineSegment Bottom(cv::Point(0, height), cv::Point(width, height));
	InsLineSegment Left(cv::Point(0, 0), cv::Point(0, height));
	InsLineSegment Right(cv::Point(width, 0), cv::Point(width, height));
	int pitchsize = 80;





	//0402zhangyuantest：提取方向1的线[45度]

	int index_lines__locate_line1 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference), 10, pointsrightcopy);
		//


		for (float angle = RAD2DEG(angleReference) - 1.0; angle < RAD2DEG(angleReference) + 1.0; angle += 0.05) {
			//[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20, angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);


			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
			index_lines__locate_line1 = getAverageMinIndex(rmss__locate);
		}
	}


	//
	//[1]找方向1的线[45度]
	double angle = DEG2RAD(RAD2DEG(angleReference) - 1.0 + 0.05*index_lines__locate_line1);
	vector<int> flag(pointsright.size(), 1);
	vector<InsLine> lines_1;
	InsLine linebase_1;    //最多点合成的一条线
	int temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);

		//动态调整点数阈值,根据当前直线在图像中的线段的长度
		int length = min(width, height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}
		int numpointsthre = length / pitchsize * 0.5;


		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		//20250424zy
		//int pointsbacky = 0;
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag[j] == 0) {    //|| abs(pointsright[j].y- pointsbacky)<pitchsize*0.5
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				//pointsbacky = pointsright[j].y;
				//
				if (points.size() > 5) {            // && points.size() % 5==1
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {                //  && rmsline < 15
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag[pointsindexes[a]] = 0;
			}
			//
			lines_1.push_back(line);
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_1 = line;
			}
		}
	}
	////[实现1]
	//for (int i = lines_1.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_1[i];
	//	double angle = linebase_1.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_1.erase(lines_1.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base1 = linebase_1.angle;
	auto is_outlier1 = [angle_base1](const InsLine& line) {
		double diff = fabs(angle_base1 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base1 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base1 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_1.erase(std::remove_if(lines_1.begin(), lines_1.end(), is_outlier1), lines_1.end());
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//[2]找方向2的线
	//0402zhangyuantest：提取方向1的线[45度]
	int index_lines__locate_line2 = 20;
	{
		vector<InsLine>lines__locate;
		vector<double>rmss__locate;
		//
		vector<cv::Point> pointsrightcopy = pointsright;
		filterPointsBetweenLines(pointsright, InsLine({ 0.5*width - 3.0*pitchsize,0.5*height }, angleReference + halfPI), InsLine({ 0.5*width + 3.0*pitchsize,0.5*height },
			angleReference + halfPI), 10, pointsrightcopy);
		//
		for (float angle = RAD2DEG(angleReference + halfPI) - 1.0; angle < RAD2DEG(angleReference + halfPI) + 1.0; angle += 0.05) {
			/////[1]实现1
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//vector<cv::Point>Centers_fit = pointsrightcopy;
			//for (int i = Centers_fit.size() - 1; i >= 0; i--) {
			//	for (auto& point : vpdExceptPoints) {
			//		if (distancepointpointpow(point, Centers_fit[i]) < 0.5) {
			//			Centers_fit.erase(Centers_fit.begin() + i);
			//		}
			//	}
			//}
			////[2]实现2
			//vector<cv::Point> vpdExceptPoints;
			//RansacLineFilterWithRespectAngle(pointsrightcopy, vpdExceptPoints, 1000, 20,
			//	angle, 0.03);
			//std::vector<bool> isExcluded(pointsrightcopy.size(), false);
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	for (auto& pt : vpdExceptPoints) {
			//		if (distancepointpointpow(pointsrightcopy[i], pt) < 0.5) {
			//			isExcluded[i] = true;
			//			break;
			//		}
			//	}
			//}
			//std::vector<cv::Point> Centers_fit;
			//for (int i = 0; i < pointsrightcopy.size(); i++) {
			//	if (!isExcluded[i]) {
			//		Centers_fit.push_back(pointsrightcopy[i]);
			//	}
			//}
			////[3]实现3
			std::vector<cv::Point> Centers_fit;
			RansacLineFilterWithRespectAngle_insidepoints(pointsrightcopy, Centers_fit, 1000, 20, angle, 0.03);




			//
			if (Centers_fit.size() < 10) {
				lines__locate.push_back(InsLine());
				rmss__locate.push_back(MaxDouble);
				continue;
			}
			//
			InsLine line;
			fitLine2D_i(Centers_fit, line);
			//计算rms
			double rmsline = 0;
			for (int j = 0; j < Centers_fit.size(); j++) {
				rmsline += pow(insmathobject.distancepointline(Centers_fit[j].x, Centers_fit[j].y, line), 2);
			}
			rmsline = sqrt(rmsline /= Centers_fit.size());
			//
			lines__locate.push_back(line);
			rmss__locate.push_back(rmsline / Centers_fit.size());
		}
		if (*min_element(rmss__locate.begin(), rmss__locate.end()) < 0.15) {
			index_lines__locate_line2 = getAverageMinIndex(rmss__locate);
		}
	}
	angle = DEG2RAD(RAD2DEG(angleReference + halfPI) - 1.0 + 0.05*index_lines__locate_line2);;
	vector<int> flag2(pointsright.size(), 1);
	vector<InsLine> lines_2;
	InsLine linebase_2;    //最多点合成的一条线
	temp = 0;
	//
	for (int i = 0; i < pointsrightsize; i++) {
		if (flag2[i] == 0) {
			continue;
		}
		//
		InsLine line(pointsright[i], angle);
		int length = min(width, height);
		{
			int numpoint;
			double x, y;
			vector <cv::Point> intersectionpoints;
			insmathobject.IntersectSegmentLine(Top, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Bottom, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Left, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			insmathobject.IntersectSegmentLine(Right, line, numpoint, x, y);
			if (numpoint > 0) {
				intersectionpoints.emplace_back(x, y);
			}
			//
			if (intersectionpoints.size() == 2) {
				length = insmathobject.distancepointpoint(intersectionpoints[0], intersectionpoints[1]);
			}

		}

		//动态调整点数阈值
		int numpointsthre = length / pitchsize * 0.5;
		//
		vector<cv::Point2d> points = { pointsright[i] };
		vector<int> pointsindexes = { i };
		for (int j = 0; j < pointsrightsize; j++) {
			if (flag2[j] == 0) {
				continue;
			}
			//
			double lineX, lineY;
			double distance = abs(insmathobject.DistancePointLine(pointsright[j].x, pointsright[j].y, line, lineX, lineY));
			if (distance < pitchsize*0.3 && i != j) {
				points.push_back(pointsright[j]);
				pointsindexes.push_back(j);
				//
				if (points.size() > 5) {
					fitLine2D(points, line);
				}
			}
		}
		//计算rms
		double rmsline = 0;
		for (int j = 0; j < points.size(); j++) {
			rmsline += pow(insmathobject.distancepointline(points[j].x, points[j].y, line), 2);
		}
		rmsline = sqrt(rmsline /= points.size());
		//
		if (points.size() > numpointsthre && rmsline < 15) {     // && rmsline < 25
			//
			for (int a = 0; a < pointsindexes.size(); a++) {
				flag2[pointsindexes[a]] = 0;
			}
			///
			lines_2.push_back(line);
			//DrawLineIns_color(displaycolor, line, cv::Scalar(255, 0, 0));
			//
			if (points.size() > temp) {
				temp = points.size();
				linebase_2 = line;
			}
		}
	}
	//////[实现1]
	//for (int i = lines_2.size() - 1; i >= 0; i--) {
	//	InsLine line = lines_2[i];
	//	double angle = linebase_2.angle;
	//	if (abs(angle - line.angle) > DEG2RAD(0.5) && abs(angle + PI - line.angle) > DEG2RAD(0.5) && abs(angle - PI - line.angle) > DEG2RAD(0.5)) {
	//		lines_2.erase(lines_2.begin() + i);
	//	}
	//}
	////[实现2]
	double angle_base2 = linebase_2.angle;
	auto is_outlier2 = [angle_base2](const InsLine& line) {
		double diff = fabs(angle_base2 - line.angle);
		return diff > DEG2RAD(0.5) && fabs(angle_base2 + CV_PI - line.angle) > DEG2RAD(0.5) && fabs(angle_base2 - CV_PI - line.angle) > DEG2RAD(0.5);
	};
	lines_2.erase(std::remove_if(lines_2.begin(), lines_2.end(), is_outlier2), lines_2.end());
	//
	if (lines_2.size() == 0) {
		return false;
	}

	///////////////////////[zhangyuandebug]
	//cv::Mat displaycolorlinetemp;
	//cv::cvtColor(inputimage, displaycolorlinetemp, cv::COLOR_BayerGR2BGR);
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 0, 255));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0, 0, 255));
	//}
	//DrawLineIns_color(displaycolorlinetemp, linebase_1, cv::Scalar(0, 0, 255));
	//DrawLineIns_color(displaycolorlinetemp, linebase_2, cv::Scalar(0, 0, 255));
	//DrawCrosses_i(displaycolorlinetemp, pointsright,45,20, cv::Scalar(0, 0, 255),2);




	time13 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	////【4】定位网格第三步：整理线，包括去掉多余、补齐缺失、补齐首尾、排序
	//【4.1】直线排序
	//方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1_;
	vector<InsLine> lines_1_sorted_;
	//
	for (int i = 0; i < lines_1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted_.push_back(lines_1[i]);
		intersectionpointsline1_.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1_, lines_1_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1_, lines_1_sorted_);
	}
	//
	if (lines_1_sorted_.size() == 0) {
		return false;
	}
	//方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2_;
	vector<InsLine> lines_2_sorted_;
	vector<int> lines_2_sorted_label_;
	//
	for (int i = 0; i < lines_2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted_.push_back(lines_2[i]);
		intersectionpointsline2_.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2_, lines_2_sorted_);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2_, lines_2_sorted_);
	}
	//
	if (lines_2_sorted_.size() == 0) {
		return false;
	}
	//
	lines_1 = lines_1_sorted_;
	lines_2 = lines_2_sorted_;







	time14 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【4.2】计算每条直线与图像边缘交集的线段
	vector<InsLineSegment> linesegment_1;
	vector<InsLineSegment> linesegment_2;
	for (int i = 0; i < lines_1.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_1[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_1.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_1.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
		}
	}
	for (int i = 0; i < lines_2.size(); i++) {
		int numpoint;
		double x, y;
		vector <cv::Point> intersectionpoints;
		insmathobject.IntersectSegmentLine(Top, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Bottom, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Left, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		insmathobject.IntersectSegmentLine(Right, lines_2[i], numpoint, x, y);
		if (numpoint > 0) {
			intersectionpoints.emplace_back(x, y);
		}
		//
		if (intersectionpoints.size() == 2) {
			linesegment_2.push_back(InsLineSegment(intersectionpoints[0], intersectionpoints[1]));
		}
		else {
			linesegment_2.push_back(InsLineSegment({ 0,0 }, { 0,0 }));
		}
	}









	time15 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//【4.3】校正line1
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);

	}
	//
	vector<int> indexerase;
	for (int i = lines_1.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x, y;
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_1[i - 1], linesegment_1[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_1[i - 1].start.x, linesegment_1[i - 1].start.y, InsLine(lines_1[i]));
		double distance_end = insmathobject.distancepointline(linesegment_1[i - 1].end.x, linesegment_1[i - 1].end.y, InsLine(lines_1[i]));
		if (abs(distance_start - distance_end) > pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	std::sort(indexerase.begin(), indexerase.end());
	auto last__1 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__1, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	//
	for (int i = 0; i < indexerase.size(); i++) {
		////zhangyuantest
		//DrawLineIns_color(displaycolorlinetemp, lines_1[indexerase[i]], cv::Scalar(0, 255, 0));
		lines_1.erase(lines_1.begin() + indexerase[i]);
	}
	//
	vector<float> lines_1_sorted_rads;
	for (int i = 0; i < lines_1.size(); i++) {
		lines_1_sorted_rads.push_back(lines_1[i].angle);
	}
	float middlelines_1_sorted_rads = computeMedian(lines_1_sorted_rads);
	linebase_1.angle = middlelines_1_sorted_rads;
	//【4.4】校正line2
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	//
	indexerase.clear();
	for (int i = lines_2.size() - 2; i >= 1; i--) {
		//
		int numPoints;
		double x, y;
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		insmathobject.IntersectSegmentSegment(linesegment_2[i - 1], linesegment_2[i], numPoints, x, y);
		if (numPoints > 0) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
		//
		double distance_start = insmathobject.distancepointline(linesegment_2[i - 1].start.x, linesegment_2[i - 1].start.y, InsLine(lines_2[i]));
		double distance_end = insmathobject.distancepointline(linesegment_2[i - 1].end.x, linesegment_2[i - 1].end.y, InsLine(lines_2[i]));
		if (abs(distance_start - distance_end) > pitchsize*0.3) {
			indexerase.push_back(i - 1);
			indexerase.push_back(i);
			continue;
		}
	}
	//
	std::sort(indexerase.begin(), indexerase.end());
	auto last__2 = std::unique(indexerase.begin(), indexerase.end());
	indexerase.erase(last__2, indexerase.end());
	std::reverse(indexerase.begin(), indexerase.end());
	for (int i = 0; i < indexerase.size(); i++) {
		lines_2.erase(lines_2.begin() + indexerase[i]);
	}
	//
	vector<float> lines_2_sorted_rads;
	for (int i = 0; i < lines_2.size(); i++) {
		lines_2_sorted_rads.push_back(lines_2[i].angle);
	}
	float middlelines_2_sorted_rads = computeMedian(lines_2_sorted_rads);
	linebase_2.angle = middlelines_2_sorted_rads;






	//////[zhangyuandebug]
	//for (int i = 0; i < lines_1.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_1[i], cv::Scalar(0, 255, 0));
	//}
	//for (int i = 0; i < lines_2.size(); i++) {
	//	DrawLineIns_color(displaycolorlinetemp, lines_2[i], cv::Scalar(0,255,0));
	//}




	//
	//[1]整理方向1的线
	//计算每条line1和linebase_2的交点
	vector<cv::Point2d> pointprojection1;
	for (int i = 0; i < lines_1.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_1[i], linebase_2, numPoints, x, y, angle);
		pointprojection1.emplace_back(x, y);
		//
		lines_1[i].angle = insmathobject.normalizeAngle_0PI(lines_1[i].angle);
	}
	//整理方向1的线
	lines_1 = processPoints(pointsright, pointprojection1, lines_1, 25, 150, 150, linebase_1.angle);
	//
	if (lines_1.size() == 0) {
		return false;
	}
	//
	//[2]整理方向2的线
	//计算每条line1和它的交点
	vector<cv::Point2d> pointprojection2;
	for (int i = 0; i < lines_2.size(); i++) {
		int numPoints; double x, y; double angle;
		insmathobject.IntersectLineLine(lines_2[i], linebase_1, numPoints, x, y, angle);
		pointprojection2.emplace_back(x, y);
		//
		lines_2[i].angle = insmathobject.normalizeAngle_0PI(lines_2[i].angle);

	}
	////整理方向2的线
	lines_2 = processPoints(pointsright, pointprojection2, lines_2, 25, 150, 150, linebase_2.angle);
	//
	if (lines_2.size() == 0) {
		return false;
	}









	time16 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//
	//[3]线路排序并给单独标号
	vector<int> indexvalid_lines1;
	vector<int> indexvalid_lines2;
	//[3-1]去除方向1中不在图像内部的线
	for (int i = 0; i < lines_1.size(); i++) {
		for (int j = 0; j < lines_2.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1[i], lines_2[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines1.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines1.begin(), indexvalid_lines1.end());
	auto last = std::unique(indexvalid_lines1.begin(), indexvalid_lines1.end());
	indexvalid_lines1.erase(last, indexvalid_lines1.end());
	//[3-2]去除方向2中不在图像内部的线
	for (int i = 0; i < lines_2.size(); i++) {
		for (int j = 0; j < lines_1.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2[i], lines_1[j], nump, x, y, angletemp);
			if (x >= bordershieldsize && y >= bordershieldsize &&
				x <= width - bordershieldsize && y <= height - bordershieldsize) {
				indexvalid_lines2.push_back(i);
				break;
			}
		}
	}
	std::sort(indexvalid_lines2.begin(), indexvalid_lines2.end());
	last = std::unique(indexvalid_lines2.begin(), indexvalid_lines2.end());
	indexvalid_lines2.erase(last, indexvalid_lines2.end());



	//[3-3]方向1线路排序：line1中的每一条和line2中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline1;
	vector<InsLine> lines_1_sorted;
	//
	for (int i = 0; i < indexvalid_lines1.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_1[indexvalid_lines1[i]], linebase_2, nump, x, y, angletemp);
		//
		lines_1_sorted.push_back(lines_1[indexvalid_lines1[i]]);
		intersectionpointsline1.emplace_back(x, y);
	}
	//
	if (linebase_1.angle > halfPI*0.5 && linebase_1.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline1, lines_1_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline1, lines_1_sorted);
	}
	//
	if (lines_1_sorted.size() == 0) {
		return false;
	}
	//
	//[3-4]方向2线路排序：line2中的每一条和line1中任意一条线计算交点，按交点x/y坐标排序
	vector<cv::Point2d> intersectionpointsline2;
	vector<InsLine> lines_2_sorted;
	vector<int> lines_2_sorted_label;
	//
	for (int i = 0; i < indexvalid_lines2.size(); i++) {
		int nump; double x; double y; double angletemp;
		insmathobject.IntersectLineLine(lines_2[indexvalid_lines2[i]], linebase_1, nump, x, y, angletemp);
		//
		lines_2_sorted.push_back(lines_2[indexvalid_lines2[i]]);
		intersectionpointsline2.emplace_back(x, y);
	}
	//
	if (linebase_2.angle > halfPI*0.5 && linebase_2.angle < halfPI*1.5) {
		sortPointsAndLinesByY(intersectionpointsline2, lines_2_sorted);
	}
	else {
		sortPointsAndLinesByX(intersectionpointsline2, lines_2_sorted);
	}
	//
	if (lines_2_sorted.size() == 0) {
		return false;
	}
	//













	time17 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());












	//【5】计算网格交点，并给出每个点的标号
	//[1]计算linesort1_baselabel和linesort2_baselabel
	int linesort1_baselabel = -1;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		if (linesort1_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort1_baselabel = i;
		}
	}
	//[2]
	int linesort2_baselabel = -1;
	for (int i = 0; i < lines_2_sorted.size(); i++) {
		if (linesort2_baselabel != -1) {
			break;
		}
		//
		int pointsnums = 0;
		for (int j = 0; j < lines_1_sorted.size(); j++) {
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_2_sorted[i], lines_1_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			else {
				pointsnums++;
			}
		}
		if (pointsnums > 5) {
			linesort2_baselabel = i;
		}
	}
	//[3]异常角度的线矫正
	double anglemin_lines_1_sorted = 0;
	for (int j = 1; j < lines_1_sorted.size() - 1; j++) {
		if (abs(lines_1_sorted[j].angle - 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_1_sorted[j - 1].angle - lines_1_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_1_sorted[j].angle = 0.5*(lines_1_sorted[j - 1].angle + lines_1_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_1_sorted[j - 1], linebase_2, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_1_sorted[j + 1], linebase_2, nump, x2, y2, angletemp);
			lines_1_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_1_sorted[j].angle);
		}
	}
	//
	double anglemin_lines_2_sorted = 0;
	for (int j = 0; j < lines_2_sorted.size(); j++) {
		if (abs(lines_2_sorted[j].angle - 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle)) > DEG2RAD(0.5) &&
			abs(lines_2_sorted[j - 1].angle - lines_2_sorted[j + 1].angle) < DEG2RAD(0.2)) {
			lines_2_sorted[j].angle = 0.5*(lines_2_sorted[j - 1].angle + lines_2_sorted[j + 1].angle);
			//线路
			int nump; double angletemp;
			double x1, y1, x2, y2;
			insmathobject.IntersectLineLine(lines_2_sorted[j - 1], linebase_1, nump, x1, y1, angletemp);
			insmathobject.IntersectLineLine(lines_2_sorted[j + 1], linebase_1, nump, x2, y2, angletemp);
			lines_2_sorted[j] = InsLine(0.5*(x1 + x2), 0.5*(y1 + y2), lines_2_sorted[j].angle);
		}
	}
	//[4]计算网格交点
	vector<cv::Point2d> pointsGriddings;
	vector<cv::Vec2i> pointsGriddings_labels;
	for (int i = 0; i < lines_1_sorted.size(); i++) {
		for (int j = 0; j < lines_2_sorted.size(); j++) {
			//
			int nump; double x; double y; double angletemp;
			insmathobject.IntersectLineLine(lines_1_sorted[i], lines_2_sorted[j], nump, x, y, angletemp);
			//
			if (x<bordershieldsize || y < bordershieldsize ||
				x > width - bordershieldsize || y >height - bordershieldsize) {
				continue;
			}
			//
			pointsGriddings.emplace_back(x, y);
			pointsGriddings_labels.push_back({ i - linesort1_baselabel,j - linesort2_baselabel });
		}
	}


















	time18 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());














	//【6】整理处理结果，包括缺失、多余、正确
	int contoursselectsize = contoursselect.size();

	////////////【原始实现】
	//vector<int> indexscontoursselect(contoursselectsize);
	//std::iota(indexscontoursselect.begin(), indexscontoursselect.end(), 0);
	//int indexscontoursselectsize = indexscontoursselect.size();
	//vector<int> distsallow_indexes;
	//vector<double> dists;
	//vector<double>distsallow_areas;
	//for (int i = 0; i < pointsGriddings.size(); i++) {
	//	distsallow_indexes.clear();
	//	dists.clear();
	//    distsallow_areas.clear();
	//	//
	//	double pointsGriddingsix = pointsGriddings[i].x;
	//	double pointsGriddingsiy = pointsGriddings[i].y;
	//	//
	//	for (int j = 0; j < indexscontoursselectsize; j++) {
	//		//
	//		if (abs(pointsGriddingsix - center_contoursselect[indexscontoursselect[j]].x) > resultacceptrange ||
	//			abs(pointsGriddingsiy - center_contoursselect[indexscontoursselect[j]].y) > resultacceptrange) {
	//			continue;
	//		}
	//		//
	//		double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[indexscontoursselect[j]]);
	//		//
	//		if (dist <= resultacceptrange) {
	//			distsallow_indexes.push_back(j);
	//			dists.push_back(dist);
	//			distsallow_areas.push_back(contoursselectarea[indexscontoursselect[j]]);
	//		}
	//	}
	//	//
	//	if (distsallow_indexes.size() == 0) {
	//		//丢点
	//		LossCenters.emplace_back(pointsGriddingsix, pointsGriddingsiy);
	//		LossCenters_labels.push_back(pointsGriddings_labels[i]);
	//	}
	//	else {
	//		//正常点
	//		int index = distsallow_indexes[max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin()];
	//		RightCenters.push_back(center_contoursselect[indexscontoursselect[index]]);
	//		RightCenters_labels.push_back(pointsGriddings_labels[i]);
	//		RightCentersIndex.push_back(indexscontoursselect[index]);
	//		//
	//		indexscontoursselect.erase(indexscontoursselect.begin()+ index);
	//		indexscontoursselectsize--;
	//	}
	//}





	////////////【测试实现】
	double gridSize = resultacceptrange * 3;     //1000           // 或者用 resultacceptrange 也可以
	using GridKey = std::pair<int, int>;
	std::unordered_map<GridKey, std::vector<int>, pair_hash> gridMap;
	// 构建 spatial grid map
	for (int i = 0; i < center_contoursselect.size(); ++i) {
		int gx = static_cast<int>(center_contoursselect[i].x / gridSize);
		int gy = static_cast<int>(center_contoursselect[i].y / gridSize);
		gridMap[{gx, gy}].push_back(i);
	}
	for (int i = 0; i < pointsGriddings.size(); i++) {
		std::vector<int> distsallow_indexes;
		std::vector<double> dists;
		std::vector<double> distsallow_areas;

		double px = pointsGriddings[i].x;
		double py = pointsGriddings[i].y;
		int gx = static_cast<int>(px / gridSize);
		int gy = static_cast<int>(py / gridSize);

		// 遍历 3x3 邻域格子
		for (int dx = -1; dx <= 1; ++dx) {
			for (int dy = -1; dy <= 1; ++dy) {
				GridKey key = { gx + dx, gy + dy };
				if (gridMap.count(key) == 0) continue;

				const std::vector<int>& candidates = gridMap[key];
				for (int j : candidates) {
					if (std::abs(px - center_contoursselect[j].x) > resultacceptrange ||
						std::abs(py - center_contoursselect[j].y) > resultacceptrange)
						continue;

					double dist = insmathobject.distancepointpoint(pointsGriddings[i], center_contoursselect[j]);
					if (dist <= resultacceptrange) {
						distsallow_indexes.push_back(j);
						dists.push_back(dist);
						distsallow_areas.push_back(contoursselectarea[j]);
					}
				}
			}
		}

		if (distsallow_indexes.empty()) {
			LossCenters.emplace_back(px, py);
			LossCenters_labels.push_back(pointsGriddings_labels[i]);
		}
		else {
			int bestIndexInVec = std::max_element(distsallow_areas.begin(), distsallow_areas.end()) - distsallow_areas.begin();
			int bestIndex = distsallow_indexes[bestIndexInVec];

			RightCenters.push_back(center_contoursselect[bestIndex]);
			RightCenters_labels.push_back(pointsGriddings_labels[i]);
			RightCentersIndex.push_back(bestIndex);

			// 从 gridMap 中删除该元素，防止重复使用
			int gx_best = static_cast<int>(center_contoursselect[bestIndex].x / gridSize);
			int gy_best = static_cast<int>(center_contoursselect[bestIndex].y / gridSize);
			auto& cell = gridMap[{gx_best, gy_best}];
			cell.erase(std::remove(cell.begin(), cell.end(), bestIndex), cell.end());
		}
	}


	for (int i = 0; i < center_contoursselect.size(); i++) {
		//
		if (find(RightCenters.begin(), RightCenters.end(), center_contoursselect[i]) == RightCenters.end()) {
			if (center_contoursselect[i].x<bordershieldsize || center_contoursselect[i].y < bordershieldsize ||
				center_contoursselect[i].x > width - bordershieldsize || center_contoursselect[i].y >height - bordershieldsize
				) {
				Labelsofcontours.push_back(-1);
				continue;
			}
			WrongCenters.push_back(center_contoursselect[i]);
			Labelsofcontours.push_back(0);
			WrongCentersIndex.push_back(i);

			//DrawCross(displaycolorfinal, center_contoursselect[i], 45, 20, cv::Scalar(0, 0, 255), 3);
		}
		else {
			Labelsofcontours.push_back(1);
		}
	}
	//
	lines.insert(lines.end(), lines_1_sorted.begin(), lines_1_sorted.end());
	lines.insert(lines.end(), lines_2_sorted.begin(), lines_2_sorted.end());
	//
	StandardCenters.clear();
	for (int i = 0; i < pointsGriddings.size(); i++) {
		StandardCenters.push_back(pointsGriddings[i]);
		StandardCenters_labels.push_back(pointsGriddings_labels[i]);
	}


	time19 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【7】计算其他输出信息：拟合圆、内接圆、外切圆、boundingbox、minareaboundingbox
	fitcircles.clear();
	outercircles.clear();
	innercircles.clear();
	if (Ifcountfitcircle) {
		fitcircles.resize(contoursselect.size());
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Point2d pdCenter; double dRadius;
			bool flag = FitCircleWithLeastSquare(contoursselect[i], pdCenter, dRadius);
			if (flag) {
				fitcircles[i] = (InsCircle(pdCenter, dRadius));
			}
			else {
				fitcircles[i] = (InsCircle(0, 0, 0));
			}
		}
	}
	if (Ifcountoutercircle) {
		outercircles.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			outercircles[i] = findMinEnclosingCircle(contoursselect[i]);
		}
	}
	if (Ifcountinnercircle) {
		outercircles.resize(contoursselect.size());
		//
//omp_set_num_threads(4);
//#pragma omp parallel for
		for (int i = 0; i < contoursselect.size(); i++) {
			innercircles[i] = (countmaxcircle(contoursselect[i]));
		}
	}
	if (Ifcountminareaboundingboxes) {
		minareaboundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::RotatedRect rectangle = cv::minAreaRect(contoursselect[i]);
			minareaboundingboxes[i] = InsRectangleAffine(rectangle.center.x, rectangle.center.y, rectangle.size.width, rectangle.size.height, DEG2RAD(rectangle.angle));
		}
	}
	if (Ifcountboundingboxes) {
		boundingboxes.resize(contoursselect.size());
		//
		for (int i = 0; i < contoursselect.size(); i++) {
			cv::Rect rectangle = cv::boundingRect(contoursselect[i]);
			boundingboxes[i] = InsRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height);
		}
	}









	////[zhangyuandebug]绘制最终处理结果
	cv::Mat displayresult;
	cv::cvtColor(inputimage, displayresult, cv::COLOR_GRAY2BGR);
	for (int i = 0; i < lines.size(); i++) {
		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
	}
	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);


	//for (int a = 0; a < StandardCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
	//		to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
	//}


	for (int a = 0; a < RightCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
			to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
	}
	for (int a = 0; a < LossCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
			to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
	}






	time20 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	timegetregionhole = ((double)cv::getTickCount() - startgetregionhole) / cv::getTickFrequency() * 1000;

	return true;
}














std::pair<int, int> getTopTwoIndices(const std::vector<int>& data) {
	if (data.size() < 2) return { -1, -1 }; // 不足两个元素

	int first = -1, second = -1;
	for (int i = 0; i < data.size(); ++i) {
		if (first == -1 || data[i] > data[first]) {
			second = first;
			first = i;
		}
		else if ((second == -1 || data[i] > data[second]) && i != first) {
			second = i;
		}
	}

	return { first, second };
}
// 判断两个点是否“几乎相等”
bool isAlmostEqual(const cv::Point2d& p1, const cv::Point2d& p2, double epsilon = 1e-6) {
	return std::abs(p1.x - p2.x) < epsilon && std::abs(p1.y - p2.y) < epsilon;
}


////////////methole提gap稳定版本

//bool InsDetectMETHole::countIntervalWidth(cv::Mat inputimage, int binarythresh, int areathresh, int pitchsize, double radiusreference, double angleReference,
//	OUT vector<GapResult>& gapresults) {
//
//	double startgap = static_cast<double>(cv::getTickCount());
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//	gapresults.clear();
//	//
//	int height = inputimage.rows;
//	int width = inputimage.cols;
//	////
//	cv::Mat imagedisplay;
//	cv::cvtColor(inputimage, imagedisplay, cv::COLOR_GRAY2BGR);
//	////
//	//【1】分割并筛选出孔区域
//	cv::Mat imagethresh;
//	cv::threshold(inputimage, imagethresh, binarythresh, 255, cv::THRESH_BINARY_INV);
//	//TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
//	//	imagethresh.rows, imagethresh.step, areathresh);
//	//【2】提取孔的轮廓中心
//	vector<vector<cv::Point>> contours;
//	cv::findContours(imagethresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//	vector<cv::Point2d> center_contours;
//	for (int i = 0; i < contours.size(); i++) {
//		if (cv::contourArea(contours[i])> areathresh) {
//			//
//			cv::Moments mu = cv::moments(contours[i]);
//			center_contours.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
//		}
//	}
//	////zhangyuandebug
//	//DrawCrosses(imagedisplay, center_contours, 45, 20, cv::Scalar(255, 0, 0), 2);
//
//
//	start = static_cast<double>(cv::getTickCount());
//	time01 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
//
//
//
//
//	//从左到右，从上到下分别投影，pitchsize范围内点的个数
//	//[1]计算x和y方向上的投影，投影值的含义是当前投影方向附近的孔数
//	cv::Mat projection_x(1, width, CV_32FC1, cv::Scalar(0));
//	cv::Mat projection_y(1, height, CV_32FC1, cv::Scalar(0));
//	int center_contourssize = center_contours.size();
//	for (int i = 0; i < center_contourssize; i++) {
//		if (width - center_contours[i].x < pitchsize) {
//			center_contours.emplace_back(width + (width - center_contours[i].x), center_contours[i].y);
//		}
//		if (height - center_contours[i].y < pitchsize) {
//			center_contours.emplace_back(center_contours[i].x, center_contours[i].y + (height - center_contours[i].y));
//		}
//	}
//	for (int i = 0; i < center_contours.size(); i++) {
//		//
//		for (int j = int(center_contours[i].x - pitchsize); j < int(center_contours[i].x); j++) {
//			if (j >= 0 && j < width) {
//				projection_x.at<float>(j)++;
//			}
//		}
//		//
//		for (int j = int(center_contours[i].y - pitchsize); j < int(center_contours[i].y); j++) {
//			if (j >= 0 && j < height) {
//				projection_y.at<float>(j)++;
//			}
//		}
//	}
//
//
//
//
//	start = static_cast<double>(cv::getTickCount());
//	time02 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
//
//
//
//
//
//
//
//	//[2]计算x方向gap的大致位置
//	//理论上列方向的孔数
//	cv::Mat gap_x(1, width, CV_32FC1, cv::Scalar(0));
//	int expected_xvalue = height / pitchsize;
//	//只要当前投影方向上孔的数量少于理论值的四分之一，标记为1
//	for (int i = 0; i < width; i++) {
//		if (projection_x.at<float>(0, i) < expected_xvalue*0.5) {   //0.25
//			gap_x.at<float>(0, i) = 1;
//		}
//	}
//	//统计1的游程
//	vector<cv::Vec2i> gapsx_temp;
//	int ff = 0;
//	for (int i = 0; i < width; i++) {
//		if (i == width - 1) {
//			if (gap_x.at<float>(0, i) == 1 && ff == 1) {
//				gapsx_temp.back()[1] = i;
//			}
//		}
//		else {
//			if (i == 0 && gap_x.at<float>(0, i) == 1) {
//				gapsx_temp.push_back({ 0,0 });
//				ff = 1;
//			}
//			if (gap_x.at<float>(0, i) == 0 && gap_x.at<float>(0, i + 1) == 1) {
//				gapsx_temp.push_back({ i,0 });
//				ff = 1;
//			}
//			if (gap_x.at<float>(0, i) == 1 && gap_x.at<float>(0, i + 1) == 0) {
//				gapsx_temp.back()[1] = i;
//				ff = 0;
//			}
//		}
//	}
//	//保留长度大于指定值的游程
//	vector<int> gaplength_x;
//	for (int i = gapsx_temp.size()-1; i >=0; i--) {
//		if (gapsx_temp[i][1]- gapsx_temp[i][0]>pitchsize*0.4) {    //0.75
//			gaplength_x.insert(gaplength_x.begin(), gapsx_temp[i][1] - gapsx_temp[i][0]+1);
//		}
//		else {
//			gapsx_temp.erase(gapsx_temp.begin()+i);
//		}
//	}
//	//只保留最长的两个满足限制的游程作为gap
//	int first = -1, second = -1;
//	for (int i = 0; i < gaplength_x.size(); ++i) {
//		if (first == -1 || gaplength_x[i] > gaplength_x[first]) {
//			second = first;
//			first = i;
//		}
//		else if ((second == -1 || gaplength_x[i] > gaplength_x[second]) && i != first) {
//			second = i;
//		}
//	}
//	//以游程中间位置指代的直线作为x方向gap的大概位置
//	vector<InsLine> ExceptBaseLines_x;
//	if (first != -1) {
//		ExceptBaseLines_x.push_back(InsLine(0.5*(gapsx_temp[first][0] + gapsx_temp[first][1]), 0, PI / 2));
//	}
//	if (second != -1) {
//		ExceptBaseLines_x.push_back(InsLine(0.5*(gapsx_temp[second][0] + gapsx_temp[second][1]), 0, PI / 2));
//	}
//
//	//[3]计算y方向gap的大致位置
//	//理论值
//	cv::Mat gap_y(1, height, CV_32FC1, cv::Scalar(0));
//	int expected_yvalue = width / pitchsize;
//	for (int i = 0; i < height; i++) {
//		if (projection_y.at<float>(0, i) < expected_yvalue*0.5) {      //0.25
//			gap_y.at<float>(0, i) = 1;
//		}
//	}
//	//
//	vector<cv::Vec2i> gapsy_temp;
//	ff = 0;
//	for (int i = 0; i < height; i++) {
//		if (i == height - 1) {
//			if (gap_y.at<float>(0, i) == 1 && ff == 1) {
//				gapsy_temp.back()[1] = i;
//			}
//		}
//		else {
//			if (i == 0 && gap_y.at<float>(0, i) == 1) {
//				gapsy_temp.push_back({ 0,0 });
//				ff = 1;
//			}
//			if (gap_y.at<float>(0, i) == 0 && gap_y.at<float>(0, i + 1) == 1) {
//				gapsy_temp.push_back({ i,0 });
//				ff = 1;
//			}
//			if (gap_y.at<float>(0, i) == 1 && gap_y.at<float>(0, i + 1) == 0) {
//				gapsy_temp.back()[1] = i;
//				ff = 0;
//			}
//		}
//	}
//	//
//	vector<int> gaplength_y;
//	for (int i = gapsy_temp.size() - 1; i >= 0; i--) {
//		if (gapsy_temp[i][1] - gapsy_temp[i][0] > pitchsize*0.4) {                  //0.75
//			gaplength_y.insert(gaplength_y.begin(), gapsy_temp[i][1] - gapsy_temp[i][0] + 1);
//		}
//		else {
//			gapsy_temp.erase(gapsy_temp.begin() + i);
//		}
//	}
//	//
//	first = -1, second = -1;
//	for (int i = 0; i < gaplength_y.size(); ++i) {
//		if (first == -1 || gaplength_y[i] > gaplength_y[first]) {
//			second = first;
//			first = i;
//		}
//		else if ((second == -1 || gaplength_y[i] > gaplength_y[second]) && i != first) {
//			second = i;
//		}
//	}
//	//
//	vector<InsLine> ExceptBaseLines_y;
//	if (first != -1) {
//		ExceptBaseLines_y.push_back(InsLine(0, 0.5*(gapsy_temp[first][0] + gapsy_temp[first][1]), 0));
//	}
//	if (second != -1) {
//		ExceptBaseLines_y.push_back(InsLine(0, 0.5*(gapsy_temp[second][0] + gapsy_temp[second][1]), 0));
//	}
//
//
//
//
//	start = static_cast<double>(cv::getTickCount());
//	time03 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
//
//
//
//
//
//
//
//	//【3】定位x方向gap(左右移动)
//	int Ifgetxgap = 1;
//	for (int i = 0; i < ExceptBaseLines_x.size(); i++) {
//		vector<cv::Point2d> center_contours_findx = center_contours;;
//		//
//		InsLine line = ExceptBaseLines_x[i];
//		//////zhangyuandebug
//		//DrawLineIns_color(imagedisplay, line, cv::Scalar(0, 255, 0));
//		//直线左移右移，直到和超过x个点距离较小
//		vector<cv::Point2d> pointsnear;
//		int countthre = 0.35*height / (1.414*pitchsize);
//		//[1]获得左线
//		int movepixel = 0;
//		InsLine lineleft = line;
//		double rmssubleft = 0;
//		while ((pointsnear.size() < countthre || rmssubleft > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
//			//lineleft = moveLineAlongPerpendicular_sub(line, movepixel);
//			lineleft = InsLine( line.start.x-movepixel, line.start.y, line.angle);
//			//判断是否已经移动到图像左边缘
//			int numPoints_temp;
//			double x_temp;
//			double y_temp;
//			double angle_temp;
//			insmathobject.IntersectLineLine(lineleft, InsLine(0, height / 2, 0), numPoints_temp, x_temp, y_temp, angle_temp);
//			if (x_temp<10) {
//				lineleft = InsLine(0, 0, PI / 2);
//				Ifgetxgap = 2;
//				break;
//			}
//			//
//			pointsnear.clear();
//			for (int i = 0; i < center_contours_findx.size(); i++) {
//				double dist = insmathobject.distancepointline(center_contours_findx[i].x, center_contours_findx[i].y, lineleft);
//				if (dist < pitchsize*0.5) {
//					pointsnear.push_back(center_contours_findx[i]);
//				}
//			}
//			movepixel++;
//			if (movepixel >= width / 2) {
//				Ifgetxgap = 0;
//				break;
//			}
//			//
//			if (pointsnear.size() >= countthre) {
//				InsLine lineleft__;
//				fitLine2D_d_fixedAngle(pointsnear,PI/2, lineleft__);
//				//计算rms
//				rmssubleft = 0;
//				for (int j = 0; j < pointsnear.size(); j++) {
//					rmssubleft += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, lineleft__), 2);
//				}
//				rmssubleft = sqrt(rmssubleft /= pointsnear.size());
//			}
//		}
//		if (Ifgetxgap != 0) {
//			////
//			//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 125, 0), 2);
//			//
//			movepixel = 0;
//			if (pointsnear.size()<3 || Ifgetxgap==2) {
//			}
//			else {
//				fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineleft);
//			}
//		}
//		//[1.5]在获得右线之前，需要把pointsnear从参与找边的点中剔除
//		center_contours_findx.erase(
//			std::remove_if(center_contours_findx.begin(), center_contours_findx.end(), [&](const cv::Point2d& p) {
//				return std::any_of(pointsnear.begin(), pointsnear.end(), [&](const cv::Point2d& q) {
//					return isAlmostEqual(p, q, 1e-6);
//					});
//				}),center_contours_findx.end());
//		//[2]获得右线
//		InsLine lineright = line;
//		double rmssubright = 0;
//		pointsnear = {};
//		movepixel = 0;
//		while ((pointsnear.size() < countthre || rmssubright > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
//			//lineright = moveLineAlongPerpendicular_add(line, movepixel);
//			lineright = InsLine(line.start.x + movepixel, line.start.y, line.angle);
//			//
//			//判断是否已经移动到图像右边缘
//			int numPoints_temp;
//			double x_temp;
//			double y_temp;
//			double angle_temp;
//			insmathobject.IntersectLineLine(lineright, InsLine(0, height / 2, 0), numPoints_temp, x_temp, y_temp, angle_temp);
//			if (x_temp > width- 10) {
//				lineright = InsLine(width-1, 0, PI / 2);
//				Ifgetxgap = 2;
//				break;
//			}
//			//
//			pointsnear.clear();
//			for (int i = 0; i < center_contours_findx.size(); i++) {
//				double dist = insmathobject.distancepointline(center_contours_findx[i].x, center_contours_findx[i].y, lineright);
//				if (dist < pitchsize*0.5) {
//					pointsnear.push_back(center_contours_findx[i]);
//				}
//			}
//			movepixel++;
//			if (movepixel >= width / 2) {
//				Ifgetxgap = 0;
//				break;
//			}
//			//
//			if (pointsnear.size() >= countthre) {
//				InsLine lineright__;
//				fitLine2D_d_fixedAngle(pointsnear,PI/2, lineright__);
//				//计算rms
//				rmssubright = 0;
//				for (int j = 0; j < pointsnear.size(); j++) {
//					rmssubright += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, lineright__), 2);
//				}
//				rmssubright = sqrt(rmssubright /= pointsnear.size());
//			}
//		}
//		if (Ifgetxgap != 0) {
//			////
//			//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 0, 125), 2);
//			//
//			if (pointsnear.size() < 3 || Ifgetxgap == 2) {
//			}
//			else {
//				fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineright);
//			}
//			//【8】整理结果
//			double lineX, lineY;
//			insmathobject.DistancePointLine(width / 2, height / 2, lineleft, lineX, lineY);
//			double lineX1, lineY1;
//			//
//			GapResult gapresult_temp;
//			gapresult_temp.IntervalWidth = insmathobject.DistancePointLine(lineX, lineY, lineright, lineX1, lineY1);
//			gapresult_temp.line1result = lineleft;
//			gapresult_temp.line2result = lineright;
//			gapresult_temp.point1result = cv::Point(lineX, lineY);
//			gapresult_temp.point2result = cv::Point(lineX1, lineY1);
//			gapresult_temp.xory = 1;
//			//
//			gapresults.push_back(gapresult_temp);
//			//zhangyuandebug
//			DrawLineIns_color_thick(imagedisplay, lineleft, cv::Scalar(0, 0, 255), 2);
//			DrawLineIns_color_thick(imagedisplay, lineright, cv::Scalar(0, 0, 255), 2);
//			cv::line(imagedisplay, cv::Point(lineX, lineY), cv::Point(lineX1, lineY1), cv::Scalar(0, 0, 255), 3);
//			cv::putText(imagedisplay, "distance:" + to_string((double)gapresult_temp.IntervalWidth), cv::Point(lineX - 500, lineY - 500),
//				cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);
//			//
//		}
//	}
//
//
//
//	//【4】定位y方向gap(上下移动)
//	int Ifgetygap = 1;
//	for(int i=0;i< ExceptBaseLines_y.size();i++)
//	{
//		vector<cv::Point2d> center_contours_findy = center_contours;;
//		//
//		InsLine line = ExceptBaseLines_y[i];
//		//直线上移下移，直到和超过x个点距离较小
//		vector<cv::Point2d> pointsnear;
//		int countthre = 0.35*width / (1.414*pitchsize);
//		//[1]获得上线
//		int movepixel = 0;
//		InsLine linetop = line;
//		double rmssubtop = 0;
//		while ((pointsnear.size() < countthre || rmssubtop > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
//			//linetop = moveLineAlongPerpendicular_sub(line, movepixel);
//			linetop = InsLine(line.start.x, line.start.y - movepixel, line.angle);
//			//
//			//判断是否已经移动到图像上边缘
//			int numPoints_temp;
//			double x_temp;
//			double y_temp;
//			double angle_temp;
//			insmathobject.IntersectLineLine(linetop, InsLine(width/2, 0, PI/2), numPoints_temp, x_temp, y_temp, angle_temp);
//			if (y_temp <10) {
//				linetop = InsLine(0, 0, 0);
//				Ifgetygap = 2;
//				break;
//			}
//			//
//			pointsnear.clear();
//			for (int i = 0; i < center_contours_findy.size(); i++) {
//				double dist = insmathobject.distancepointline(center_contours_findy[i].x, center_contours_findy[i].y, linetop);
//				if (dist < pitchsize*0.5) {
//					pointsnear.push_back(center_contours_findy[i]);
//				}
//			}
//			movepixel++;
//			if (movepixel >= height / 2) {
//				Ifgetygap = 0;
//				break;
//			}
//			//
//			if (pointsnear.size() >= countthre) {
//				InsLine linetop__;
//				fitLine2D_d(pointsnear, linetop__);
//				//计算rms
//				rmssubtop = 0;
//				for (int j = 0; j < pointsnear.size(); j++) {
//					rmssubtop += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linetop__), 2);
//				}
//				rmssubtop = sqrt(rmssubtop /= pointsnear.size());
//
//			}
//		}
//		if (Ifgetygap != 0) {
//			//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 125, 0), 2);
//			////
//			movepixel = 0;
//			//
//			if (pointsnear.size() < 3 || Ifgetygap == 2) {
//			}
//			else {
//				fitLine2D_d_fixedAngle(pointsnear, 0, linetop);
//			}
//		}
//		//[1.5]在获得下线之前，需要把pointsnear从参与找边的点中剔除
//		center_contours_findy.erase(
//			std::remove_if(center_contours_findy.begin(), center_contours_findy.end(), [&](const cv::Point2d& p) {
//				return std::any_of(pointsnear.begin(), pointsnear.end(), [&](const cv::Point2d& q) {
//					return isAlmostEqual(p, q, 1e-6);
//					});
//				}), center_contours_findy.end());
//		//[2]获得下线
//		InsLine linebottom = line;
//		double rmssubbottom = 0;
//		pointsnear = {};
//		movepixel = 0;
//		while ((pointsnear.size() < countthre || rmssubbottom > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
//			//linebottom = moveLineAlongPerpendicular_add(line, movepixel);
//			linebottom = InsLine(line.start.x, line.start.y + movepixel, line.angle);
//			//
//			//判断是否已经移动到图像下边缘
//			int numPoints_temp;
//			double x_temp;
//			double y_temp;
//			double angle_temp;
//			insmathobject.IntersectLineLine(linebottom, InsLine(width / 2, 0, PI / 2), numPoints_temp, x_temp, y_temp, angle_temp);
//			if (y_temp > height - 10) {
//				linebottom = InsLine(0, height, 0);
//				Ifgetygap = 2;
//				break;
//			}
//			//
//			pointsnear.clear();
//			for (int i = 0; i < center_contours_findy.size(); i++) {
//				double dist = insmathobject.distancepointline(center_contours_findy[i].x, center_contours_findy[i].y, linebottom);
//				if (dist < pitchsize*0.5) {
//					pointsnear.push_back(center_contours_findy[i]);
//				}
//			}
//			movepixel++;
//			if (movepixel >= width / 2) {
//				Ifgetygap = 0;
//				break;
//			}
//			//
//			if (pointsnear.size() >= countthre) {
//				InsLine linebottom__;
//				fitLine2D_d_fixedAngle(pointsnear,0, linebottom__);
//				//计算rms
//				rmssubbottom = 0;
//				for (int j = 0; j < pointsnear.size(); j++) {
//					rmssubbottom += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linebottom__), 2);
//				}
//				rmssubbottom = sqrt(rmssubbottom /= pointsnear.size());
//			}
//		}
//		if (Ifgetygap != 0) {
//			////
//			//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 0, 125), 2);
//			////
//			if (pointsnear.size() < 3 || Ifgetygap == 2) {
//			}
//			else {
//				fitLine2D_d_fixedAngle(pointsnear, 0, linebottom);
//			}
//			//linebottom = moveLineAlongPerpendicular_add(linebottom, radiusreference);
//
//			//【8】整理结果
//			double lineX, lineY;
//			insmathobject.DistancePointLine(width / 2, height / 2, linetop, lineX, lineY);
//			double lineX1, lineY1;
//			//
//			GapResult gapresult_temp;
//			gapresult_temp.IntervalWidth = insmathobject.DistancePointLine(lineX, lineY, linebottom, lineX1, lineY1);
//			gapresult_temp.line1result = linetop;
//			gapresult_temp.line2result = linebottom;
//			gapresult_temp.point1result = cv::Point(lineX, lineY);
//			gapresult_temp.point2result = cv::Point(lineX1, lineY1);
//			gapresult_temp.xory = 2;
//			//
//			gapresults.push_back(gapresult_temp);
//			//zhangyuandebug
//			DrawLineIns_color_thick(imagedisplay, linetop, cv::Scalar(0, 0, 255), 2);
//			DrawLineIns_color_thick(imagedisplay, linebottom, cv::Scalar(0, 0, 255), 2);
//			cv::line(imagedisplay, cv::Point(lineX, lineY), cv::Point(lineX1, lineY1), cv::Scalar(0, 0, 255), 3);
//			cv::putText(imagedisplay, "distance:" + to_string((double)gapresult_temp.IntervalWidth), cv::Point(lineX - 500, lineY - 500),
//				cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);
//			//
//		}
//	}
//
//
//
//
//	timegap = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
//	time04 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
//
//
//
//
//	return gapresults.size();   //gapresults.size()
//}


///////////metmold提gap测试版本

bool InsDetectMETHole::countIntervalWidth(cv::Mat inputimage, int binarythresh, int areathresh, int pitchsize, double radiusreference, double angleReference,
	OUT vector<GapResult>& gapresults) {
	try {
		double startgap = static_cast<double>(cv::getTickCount());
		start = static_cast<double>(cv::getTickCount());



		gapresults.clear();
		//
		int height = inputimage.rows;
		int width = inputimage.cols;
		////
		cv::Mat imagedisplay;
		cv::cvtColor(inputimage, imagedisplay, cv::COLOR_GRAY2BGR);
		////
		//【1】分割并筛选出孔区域
		cv::Mat imagethresh;
		cv::threshold(inputimage, imagethresh, binarythresh, 255, cv::THRESH_BINARY_INV);
		//TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
		//	imagethresh.rows, imagethresh.step, areathresh);
		//【2】提取孔的轮廓中心
		vector<vector<cv::Point>> contours;
		cv::findContours(imagethresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
		vector<cv::Point2d> center_contours;
		for (int i = 0; i < contours.size(); i++) {
			if (cv::contourArea(contours[i]) > areathresh) {
				//
				cv::Moments mu = cv::moments(contours[i]);
				center_contours.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
			}
		}
		////zhangyuandebug
		DrawCrosses(imagedisplay, center_contours, 45, 20, cv::Scalar(255, 0, 0), 2);


		start = static_cast<double>(cv::getTickCount());
		time01 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;




		//从左到右，从上到下分别投影，pitchsize范围内点的个数
		//[1]计算x和y方向上的投影，投影值的含义是当前投影方向附近的孔数
		cv::Mat projection_x(1, width, CV_32FC1, cv::Scalar(0));
		cv::Mat projection_y(1, height, CV_32FC1, cv::Scalar(0));
		int center_contourssize = center_contours.size();
		for (int i = 0; i < center_contourssize; i++) {
			if (width - center_contours[i].x < pitchsize) {
				center_contours.emplace_back(width + (width - center_contours[i].x), center_contours[i].y);
			}
			if (height - center_contours[i].y < pitchsize) {
				center_contours.emplace_back(center_contours[i].x, center_contours[i].y + (height - center_contours[i].y));
			}
		}
		for (int i = 0; i < center_contours.size(); i++) {
			//
			for (int j = int(center_contours[i].x - pitchsize); j < int(center_contours[i].x); j++) {
				if (j >= 0 && j < width) {
					projection_x.at<float>(0, j)++;
				}
			}
			//
			for (int j = int(center_contours[i].y - pitchsize); j < int(center_contours[i].y); j++) {
				if (j >= 0 && j < height) {
					projection_y.at<float>(0, j)++;
				}
			}
		}




		start = static_cast<double>(cv::getTickCount());
		time02 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;







		//[2]计算x方向gap的大致位置
		//理论上列方向的孔数
		cv::Mat gap_x(1, width, CV_32FC1, cv::Scalar(0));
		int expected_xvalue = height / pitchsize;
		//只要当前投影方向上孔的数量少于理论值的四分之一，标记为1
		for (int i = 0; i < width; i++) {
			if (projection_x.at<float>(0, i) < expected_xvalue*0.5) {   //0.25
				gap_x.at<float>(0, i) = 1;
			}
		}
		//统计1的游程
		vector<cv::Vec2i> gapsx_temp;
		int ff = 0;
		for (int i = 0; i < width; i++) {
			if (i == width - 1) {
				if (gap_x.at<float>(0, i) == 1 && ff == 1) {
					if (gapsx_temp.size() > 0) {
						gapsx_temp.back()[1] = i;
					}
				}
			}
			else {
				if (i == 0 && gap_x.at<float>(0, i) == 1) {
					gapsx_temp.push_back({ 0,0 });
					ff = 1;
				}
				if (gap_x.at<float>(0, i) == 0 && gap_x.at<float>(0, i + 1) == 1) {
					gapsx_temp.push_back({ i,0 });
					ff = 1;
				}
				if (gap_x.at<float>(0, i) == 1 && gap_x.at<float>(0, i + 1) == 0) {
					if (gapsx_temp.size() > 0) {
						gapsx_temp.back()[1] = i;
					}
					ff = 0;
				}
			}
		}
		//保留长度大于指定值的游程
		vector<int> gaplength_x;
		for (int i = gapsx_temp.size() - 1; i >= 0; i--) {
			if (gapsx_temp[i][1] - gapsx_temp[i][0] > pitchsize*0.4) {    //0.75
				gaplength_x.insert(gaplength_x.begin(), gapsx_temp[i][1] - gapsx_temp[i][0] + 1);
			}
			else {
				gapsx_temp.erase(gapsx_temp.begin() + i);
			}
		}
		//只保留最长的两个满足限制的游程作为gap
		int first = -1, second = -1;
		for (int i = 0; i < gaplength_x.size(); ++i) {
			if (first == -1 || gaplength_x[i] > gaplength_x[first]) {
				second = first;
				first = i;
			}
			else if ((second == -1 || gaplength_x[i] > gaplength_x[second]) && i != first) {
				second = i;
			}
		}
		//以游程中间位置指代的直线作为x方向gap的大概位置
		vector<InsLine> ExceptBaseLines_x;
		if (first != -1) {
			ExceptBaseLines_x.push_back(InsLine(0.5*(gapsx_temp[first][0] + gapsx_temp[first][1]), 0, PI / 2));
		}
		if (second != -1) {
			ExceptBaseLines_x.push_back(InsLine(0.5*(gapsx_temp[second][0] + gapsx_temp[second][1]), 0, PI / 2));
		}

		//[3]计算y方向gap的大致位置
		//理论值
		cv::Mat gap_y(1, height, CV_32FC1, cv::Scalar(0));
		int expected_yvalue = width / pitchsize;
		for (int i = 0; i < height; i++) {
			if (projection_y.at<float>(0, i) < expected_yvalue*0.5) {      //0.25
				gap_y.at<float>(0, i) = 1;
			}
		}
		//
		vector<cv::Vec2i> gapsy_temp;
		ff = 0;
		for (int i = 0; i < height; i++) {
			if (i == height - 1) {
				if (gap_y.at<float>(0, i) == 1 && ff == 1) {
					if (gapsy_temp.size() > 0) {
						gapsy_temp.back()[1] = i;
					}
				}
			}
			else {
				if (i == 0 && gap_y.at<float>(0, i) == 1) {
					gapsy_temp.push_back({ 0,0 });
					ff = 1;
				}
				if (gap_y.at<float>(0, i) == 0 && gap_y.at<float>(0, i + 1) == 1) {
					gapsy_temp.push_back({ i,0 });
					ff = 1;
				}
				if (gap_y.at<float>(0, i) == 1 && gap_y.at<float>(0, i + 1) == 0) {
					if (gapsy_temp.size() > 0) {
						gapsy_temp.back()[1] = i;
					}
					ff = 0;
				}
			}
		}
		//
		vector<int> gaplength_y;
		for (int i = gapsy_temp.size() - 1; i >= 0; i--) {
			if (gapsy_temp[i][1] - gapsy_temp[i][0] > pitchsize*0.4) {                  //0.75
				gaplength_y.insert(gaplength_y.begin(), gapsy_temp[i][1] - gapsy_temp[i][0] + 1);
			}
			else {
				gapsy_temp.erase(gapsy_temp.begin() + i);
			}
		}
		//
		first = -1, second = -1;
		for (int i = 0; i < gaplength_y.size(); ++i) {
			if (first == -1 || gaplength_y[i] > gaplength_y[first]) {
				second = first;
				first = i;
			}
			else if ((second == -1 || gaplength_y[i] > gaplength_y[second]) && i != first) {
				second = i;
			}
		}
		//
		vector<InsLine> ExceptBaseLines_y;
		if (first != -1) {
			ExceptBaseLines_y.push_back(InsLine(0, 0.5*(gapsy_temp[first][0] + gapsy_temp[first][1]), 0));
		}
		if (second != -1) {
			ExceptBaseLines_y.push_back(InsLine(0, 0.5*(gapsy_temp[second][0] + gapsy_temp[second][1]), 0));
		}




		start = static_cast<double>(cv::getTickCount());
		time03 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;







		//【3】定位x方向gap(左右移动)
		int Ifgetxgap = 1;
		for (int i = 0; i < ExceptBaseLines_x.size(); i++) {
			vector<cv::Point2d> center_contours_findx = center_contours;;
			//
			InsLine line = ExceptBaseLines_x[i];
			//////zhangyuandebug
			//DrawLineIns_color(imagedisplay, line, cv::Scalar(0, 255, 0));
			//直线左移右移，直到和超过x个点距离较小
			vector<cv::Point2d> pointsnear;
			int countthre = 0.35*height / (1.414*pitchsize);
			//[1]获得左线
			int movepixel = 0;
			InsLine lineleft = line;
			double rmssubleft = 0;
			while ((pointsnear.size() < countthre || rmssubleft > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
				//lineleft = moveLineAlongPerpendicular_sub(line, movepixel);
				lineleft = InsLine(line.start.x - movepixel, line.start.y, line.angle);
				//判断是否已经移动到图像左边缘
				int numPoints_temp;
				double x_temp;
				double y_temp;
				double angle_temp;
				insmathobject.IntersectLineLine(lineleft, InsLine(0, height / 2, 0), numPoints_temp, x_temp, y_temp, angle_temp);
				if (x_temp < 10) {
					lineleft = InsLine(0, 0, PI / 2);
					Ifgetxgap = 2;
					break;
				}
				//
				pointsnear.clear();
				for (int i = 0; i < center_contours_findx.size(); i++) {
					double dist = insmathobject.distancepointline(center_contours_findx[i].x, center_contours_findx[i].y, lineleft);
					if (dist < pitchsize*0.5) {
						pointsnear.push_back(center_contours_findx[i]);
					}
				}
				movepixel++;
				if (movepixel >= width / 2) {
					Ifgetxgap = 0;
					break;
				}
				//
				if (pointsnear.size() >= countthre) {
					InsLine lineleft__;
					fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineleft__);
					//计算rms
					rmssubleft = 0;
					for (int j = 0; j < pointsnear.size(); j++) {
						rmssubleft += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, lineleft__), 2);
					}
					rmssubleft = sqrt(rmssubleft /= pointsnear.size());
				}
			}
			if (Ifgetxgap != 0) {
				////
				//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 125, 0), 2);
				//
				movepixel = 0;
				if (pointsnear.size() < 3 || Ifgetxgap == 2) {
				}
				else {
					fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineleft);
				}
			}
			//[1.5]在获得右线之前，需要把pointsnear从参与找边的点中剔除
			center_contours_findx.erase(
				std::remove_if(center_contours_findx.begin(), center_contours_findx.end(), [&](const cv::Point2d& p) {
					return std::any_of(pointsnear.begin(), pointsnear.end(), [&](const cv::Point2d& q) {
						return isAlmostEqual(p, q, 1e-6);
						});
					}), center_contours_findx.end());
			//[2]获得右线
			InsLine lineright = line;
			double rmssubright = 0;
			pointsnear = {};
			movepixel = 0;
			while ((pointsnear.size() < countthre || rmssubright > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
				//lineright = moveLineAlongPerpendicular_add(line, movepixel);
				lineright = InsLine(line.start.x + movepixel, line.start.y, line.angle);
				//
				//判断是否已经移动到图像右边缘
				int numPoints_temp;
				double x_temp;
				double y_temp;
				double angle_temp;
				insmathobject.IntersectLineLine(lineright, InsLine(0, height / 2, 0), numPoints_temp, x_temp, y_temp, angle_temp);
				if (x_temp > width - 10) {
					lineright = InsLine(width - 1, 0, PI / 2);
					Ifgetxgap = 2;
					break;
				}
				//
				pointsnear.clear();
				for (int i = 0; i < center_contours_findx.size(); i++) {
					double dist = insmathobject.distancepointline(center_contours_findx[i].x, center_contours_findx[i].y, lineright);
					if (dist < pitchsize*0.5) {
						pointsnear.push_back(center_contours_findx[i]);
					}
				}
				movepixel++;
				if (movepixel >= width / 2) {
					Ifgetxgap = 0;
					break;
				}
				//
				if (pointsnear.size() >= countthre) {
					InsLine lineright__;
					fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineright__);
					//计算rms
					rmssubright = 0;
					for (int j = 0; j < pointsnear.size(); j++) {
						rmssubright += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, lineright__), 2);
					}
					rmssubright = sqrt(rmssubright /= pointsnear.size());
				}
			}
			if (Ifgetxgap != 0) {
				////
				//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 0, 125), 2);
				//
				if (pointsnear.size() < 3 || Ifgetxgap == 2) {
				}
				else {
					fitLine2D_d_fixedAngle(pointsnear, PI / 2, lineright);
				}
				//【8】整理结果
				double lineX, lineY;
				insmathobject.DistancePointLine(width / 2, height / 2, lineleft, lineX, lineY);
				double lineX1, lineY1;
				//
				GapResult gapresult_temp;
				gapresult_temp.IntervalWidth = insmathobject.DistancePointLine(lineX, lineY, lineright, lineX1, lineY1);
				gapresult_temp.line1result = lineleft;
				gapresult_temp.line2result = lineright;
				gapresult_temp.point1result = cv::Point(lineX, lineY);
				gapresult_temp.point2result = cv::Point(lineX1, lineY1);
				gapresult_temp.xory = 1;
				//
				gapresults.push_back(gapresult_temp);
				//zhangyuandebug
				DrawLineIns_color_thick(imagedisplay, lineleft, cv::Scalar(0, 0, 255), 2);
				DrawLineIns_color_thick(imagedisplay, lineright, cv::Scalar(0, 0, 255), 2);
				cv::line(imagedisplay, cv::Point(lineX, lineY), cv::Point(lineX1, lineY1), cv::Scalar(0, 0, 255), 3);
				cv::putText(imagedisplay, "distance:" + to_string((double)gapresult_temp.IntervalWidth), cv::Point(lineX - 500, lineY - 500),
					cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);
				//
			}
		}



		//【4】定位y方向gap(上下移动)
		int Ifgetygap = 1;
		for (int i = 0; i < ExceptBaseLines_y.size(); i++)
		{
			vector<cv::Point2d> center_contours_findy = center_contours;;
			//
			InsLine line = ExceptBaseLines_y[i];
			//直线上移下移，直到和超过x个点距离较小
			vector<cv::Point2d> pointsnear;
			int countthre = 0.35*width / (1.414*pitchsize);
			//[1]获得上线
			int movepixel = 0;
			InsLine linetop = line;
			double rmssubtop = 0;
			while ((pointsnear.size() < countthre || rmssubtop > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
				//linetop = moveLineAlongPerpendicular_sub(line, movepixel);
				linetop = InsLine(line.start.x, line.start.y - movepixel, line.angle);
				//
				//判断是否已经移动到图像上边缘
				int numPoints_temp;
				double x_temp;
				double y_temp;
				double angle_temp;
				insmathobject.IntersectLineLine(linetop, InsLine(width / 2, 0, PI / 2), numPoints_temp, x_temp, y_temp, angle_temp);
				if (y_temp < 10) {
					linetop = InsLine(0, 0, 0);
					Ifgetygap = 2;
					break;
				}
				//
				pointsnear.clear();
				for (int i = 0; i < center_contours_findy.size(); i++) {
					double dist = insmathobject.distancepointline(center_contours_findy[i].x, center_contours_findy[i].y, linetop);
					if (dist < pitchsize*0.5) {
						pointsnear.push_back(center_contours_findy[i]);
					}
				}
				movepixel++;
				if (movepixel >= height / 2) {
					Ifgetygap = 0;
					break;
				}
				//
				if (pointsnear.size() >= countthre) {
					InsLine linetop__;
					fitLine2D_d(pointsnear, linetop__);
					//计算rms
					rmssubtop = 0;
					for (int j = 0; j < pointsnear.size(); j++) {
						rmssubtop += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linetop__), 2);
					}
					rmssubtop = sqrt(rmssubtop /= pointsnear.size());

				}
			}
			if (Ifgetygap != 0) {
				//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 125, 0), 2);
				////
				movepixel = 0;
				//
				if (pointsnear.size() < 3 || Ifgetygap == 2) {
				}
				else {
					fitLine2D_d_fixedAngle(pointsnear, 0, linetop);
				}
			}
			//[1.5]在获得下线之前，需要把pointsnear从参与找边的点中剔除
			center_contours_findy.erase(
				std::remove_if(center_contours_findy.begin(), center_contours_findy.end(), [&](const cv::Point2d& p) {
					return std::any_of(pointsnear.begin(), pointsnear.end(), [&](const cv::Point2d& q) {
						return isAlmostEqual(p, q, 1e-6);
						});
					}), center_contours_findy.end());
			//[2]获得下线
			InsLine linebottom = line;
			double rmssubbottom = 0;
			pointsnear = {};
			movepixel = 0;
			while ((pointsnear.size() < countthre || rmssubbottom > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
				//linebottom = moveLineAlongPerpendicular_add(line, movepixel);
				linebottom = InsLine(line.start.x, line.start.y + movepixel, line.angle);
				//
				//判断是否已经移动到图像下边缘
				int numPoints_temp;
				double x_temp;
				double y_temp;
				double angle_temp;
				insmathobject.IntersectLineLine(linebottom, InsLine(width / 2, 0, PI / 2), numPoints_temp, x_temp, y_temp, angle_temp);
				if (y_temp > height - 10) {
					linebottom = InsLine(0, height, 0);
					Ifgetygap = 2;
					break;
				}
				//
				pointsnear.clear();
				for (int i = 0; i < center_contours_findy.size(); i++) {
					double dist = insmathobject.distancepointline(center_contours_findy[i].x, center_contours_findy[i].y, linebottom);
					if (dist < pitchsize*0.5) {
						pointsnear.push_back(center_contours_findy[i]);
					}
				}
				movepixel++;
				if (movepixel >= width / 2) {
					Ifgetygap = 0;
					break;
				}
				//
				if (pointsnear.size() >= countthre) {
					InsLine linebottom__;
					fitLine2D_d_fixedAngle(pointsnear, 0, linebottom__);
					//计算rms
					rmssubbottom = 0;
					for (int j = 0; j < pointsnear.size(); j++) {
						rmssubbottom += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linebottom__), 2);
					}
					rmssubbottom = sqrt(rmssubbottom /= pointsnear.size());
				}
			}
			if (Ifgetygap != 0) {
				////
				//DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 0, 125), 2);
				////
				if (pointsnear.size() < 3 || Ifgetygap == 2) {
				}
				else {
					fitLine2D_d_fixedAngle(pointsnear, 0, linebottom);
				}
				//linebottom = moveLineAlongPerpendicular_add(linebottom, radiusreference);

				//【8】整理结果
				double lineX, lineY;
				insmathobject.DistancePointLine(width / 2, height / 2, linetop, lineX, lineY);
				double lineX1, lineY1;
				//
				GapResult gapresult_temp;
				gapresult_temp.IntervalWidth = insmathobject.DistancePointLine(lineX, lineY, linebottom, lineX1, lineY1);
				gapresult_temp.line1result = linetop;
				gapresult_temp.line2result = linebottom;
				gapresult_temp.point1result = cv::Point(lineX, lineY);
				gapresult_temp.point2result = cv::Point(lineX1, lineY1);
				gapresult_temp.xory = 2;
				//
				gapresults.push_back(gapresult_temp);
				//zhangyuandebug
				DrawLineIns_color_thick(imagedisplay, linetop, cv::Scalar(0, 0, 255), 2);
				DrawLineIns_color_thick(imagedisplay, linebottom, cv::Scalar(0, 0, 255), 2);
				cv::line(imagedisplay, cv::Point(lineX, lineY), cv::Point(lineX1, lineY1), cv::Scalar(0, 0, 255), 3);
				cv::putText(imagedisplay, "distance:" + to_string((double)gapresult_temp.IntervalWidth), cv::Point(lineX - 500, lineY - 500),
					cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);
				//
			}
		}




		timegap = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;
		time04 = ((double)cv::getTickCount() - startgap) / cv::getTickFrequency() * 1000;




	}
	catch (...) {
		cv::imwrite("D:\errorimage_methole_zyins.bmp", inputimage);
	}
	
	return gapresults.size();   //gapresults.size()
}





bool InsDetectMETHole::GetUnionContourFromImage(cv::Mat& imageinput, int binarythreshlow, int binarythreshhigh, int areathresh, double radiusreference,
	int unionsize, vector<vector<cv::Point>>& contoursselect) {
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	//【1】预处理,分割并筛选面积满足条件的认为是孔
	cv::Mat imagethresh;
	cv::threshold(imageinput, imagethresh, binarythreshlow, 255, cv::THRESH_BINARY_INV);   ///150
	//TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
	//	imagethresh.rows, imagethresh.step, 20);
	//没有经过面积筛选的所有region
	std::vector<Region> connectionsimagethresh;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethresh, connectionsimagethresh, 0, 0, -1);	//经过面积筛选的region
	//


	//
	cv::Mat imagethreshdilate;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(radiusreference / 2, radiusreference / 2));
	//TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
	//	imagethresh.rows, imagethresh.step, areathresh);
	cv::dilate(imagethresh, imagethreshdilate, kernel);
	//zhangyuantest
	cv::Mat imagetest = imageinput.clone();
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++) {
			if (imagethreshdilate.at<uchar>(r, c) == 0) {
				imagetest.at<uchar>(r, c) = 255;
			}
		}
	}
	//
	cv::threshold(imagetest, imagethreshdilate, binarythreshhigh, 255, cv::THRESH_BINARY_INV);
	vector<Region>connectionsimagethresh_;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethresh_, 0, 0, -1);	//经过面积筛选的region
	//只保留connectionsimagethresh中和imagethresh有交集的部分
	seletshapeproto(connectionsimagethresh_, imagethresh, connectionsimagethresh);


	//																											//
	kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
	cv::dilate(imagethreshdilate, imagethreshdilate, kernel);
	TM_ClearComponentLessThanSpecificSize(imagethreshdilate.data, imagethreshdilate.data, imagethreshdilate.cols,
		imagethreshdilate.rows, imagethreshdilate.step, areathresh);
	//
	std::vector<Region> connectionsimagethreshdilate;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
	//
	vector<vector<cv::Point>> contoursselect_temp;
	//
	for (int a = 0; a < connectionsimagethreshdilate.size(); a++) {
		vector<Region> contour;
		Region& region = connectionsimagethreshdilate[a];
		int regionrowstart = region.rowstart;
		int regionrowend = region.rowend;

		for (int j = 0; j < connectionsimagethresh.size(); j++) {
			//
			Region& region2 = connectionsimagethresh[j];
			int region2rowstart = region2.rowstart;
			int region2rowend = region2.rowend;
			//有没有行上的交集
			if (region2.rowstart > region.rowend || region2.rowend < region.rowstart) {
				continue;
			}
			//遍历有交集的行，判断对应行上列有没有交集
			int flagintersection = 0;
			for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
				for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
					if (r1 == r2) {
						//开始判断列
						for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
							for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
								if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
									region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
									) {
									flagintersection = 1;
									break;
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
						if (flagintersection == 1) {
							break;
						}
					}
				}
				if (flagintersection == 1) {
					break;
				}
			}
			if (flagintersection == 1) {
				////转轮廓1
				//vector<vector<cv::Point>> contour_;
				//insgetcontoursobject.GetContourByRegion(region2, contour_, 0, 0);
				//if (contour_.size() > 0) {
				//	contour.insert(contour.end(), contour_[0].begin(), contour_[0].end());
				//}

				//转轮廓2

				contour.push_back(region2);
			}
		}
		//
		vector<cv::Point> contour_;
		for (int b = 0; b < contour.size(); b++) {
			vector<cv::Point> contourb;
			insgetcontoursobject.TransToRegion_Points(contour[b], contourb);
			contour_.insert(contour_.end(), contourb.begin(), contourb.end());
		}
		if (contour_.size() > 0) {

			contoursselect_temp.push_back(contour_);
		}
	}
	//
	cv::Mat contoursselect_temp_mat(imageinput.rows, imageinput.cols, CV_8UC1, cv::Scalar(0));
	cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
	cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	//
	return true;
}







bool InsDetectMETHole::GetUnionContourFromImage(cv::Mat& imageinput, int binarythresh, int areathresh, int unionsize, vector<vector<cv::Point>>& contoursselect) {
	//
	cv::Mat imagethresh;
	cv::threshold(imageinput, imagethresh, binarythresh, 255, cv::THRESH_BINARY_INV);   ///150
	//没有经过面积筛选的所有region
	std::vector<Region> connectionsimagethresh;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethresh, connectionsimagethresh, 0, 0, -1);	//经过面积筛选的region
	//
	TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
		imagethresh.rows, imagethresh.step, areathresh);
	//
	cv::Mat imagethreshdilate;
	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(unionsize, unionsize));
	cv::dilate(imagethresh, imagethreshdilate, kernel);
	std::vector<Region> connectionsimagethreshdilate;
	insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
	//
	vector<vector<cv::Point>> contoursselect_temp;
	//
	for (int a = 0; a < connectionsimagethreshdilate.size(); a++) {
		vector<cv::Point> contour;
		Region& region = connectionsimagethreshdilate[a];
		int regionrowstart = region.rowstart;
		int regionrowend = region.rowend;

		for (int j = 0; j < connectionsimagethresh.size(); j++) {
			//
			Region& region2 = connectionsimagethresh[j];
			int region2rowstart = region2.rowstart;
			int region2rowend = region2.rowend;
			//有没有行上的交集
			if (region2.rowstart > region.rowend || region2.rowend < region.rowstart) {
				continue;
			}
			//遍历有交集的行，判断对应行上列有没有交集
			int flagintersection = 0;
			for (int r1 = regionrowstart; r1 <= regionrowend; r1++) {
				for (int r2 = region2rowstart; r2 <= region2rowend; r2++) {
					if (r1 == r2) {
						//开始判断列
						for (int cf1 = 0; cf1 < region.col_informations[r1 - regionrowstart].size(); cf1 += 2) {
							for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2rowstart].size(); cf2 += 2) {
								if (region.col_informations[r1 - regionrowstart][cf1] <= region2.col_informations[r2 - region2rowstart][cf2 + 1] &&
									region.col_informations[r1 - regionrowstart][cf1 + 1] >= region2.col_informations[r2 - region2rowstart][cf2]
									) {
									flagintersection = 1;
									break;
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
						if (flagintersection == 1) {
							break;
						}
					}
				}
				if (flagintersection == 1) {
					break;
				}
			}
			if (flagintersection == 1) {
				////转轮廓1
				//vector<vector<cv::Point>> contour_;
				//insgetcontoursobject.GetContourByRegion(region2, contour_, 0, 0);
				//if (contour_.size() > 0) {
				//	contour.insert(contour.end(), contour_[0].begin(), contour_[0].end());
				//}

				//转轮廓2
				vector<cv::Point> contour_;
				insgetcontoursobject.TransToRegion_Points(region2, contour_);
				if (contour_.size() > 0) {
					contour.insert(contour.end(), contour_.begin(), contour_.end());
				}
			}
		}
		//
		contoursselect_temp.push_back(contour);
	}
	//
	cv::Mat contoursselect_temp_mat(imageinput.rows, imageinput.cols, CV_8UC1, cv::Scalar(0));
	cv::drawContours(contoursselect_temp_mat, contoursselect_temp, -1, 255);
	cv::findContours(contoursselect_temp_mat, contoursselect, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	return true;
}



void InsDetectMETHole::RansacLineFilter(const vector<cv::Point2d>& points, vector<cv::Point2d>&vpdExceptPoints,int m_nMaxiterations,float m_dSigma)
{
	unsigned int n = points.size();
	if (n < 2) {
		return;
	}

	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point2d>vpdTemp;
	//int iterations = log(1 - 0.99) / (log(1 - (1.00 / n)))*10;
	m_nMaxiterations = log(1 - 0.99) / (log(1 - (1.00 / n))) * 10;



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


void  InsDetectMETHole::RansacLineFilterWithRespectAngle(const vector<cv::Point2d>& points, vector<cv::Point2d>&vpdExceptPoints, int m_nMaxiterations, float m_dSigmaThre,
	float m_respectAngle, float m_dSigmaAngle)
{
	unsigned int n = points.size();
	if (n < 2) {
		return;
	}
	//
	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point2d>vpdTemp;
	//
	int iterationnums = 0;
	//
	for (int k = 0; k < m_nMaxiterations * 4; k++)
	{
		if (iterationnums > m_nMaxiterations) {
			break;
		}
		//
		int i1 = 0, i2 = 0;
		while (i1 == i2)
		{
			i1 = random(n);
			i2 = random(n);
		}
		const cv::Point2d& p1 = points[i1];
		const cv::Point2d& p2 = points[i2];
		//只保留符合指定的角度范围的直线
		double dx = p2.x - p1.x;
		double dy = p2.y - p1.y;
		double angleRad = std::atan2(dy, dx);
		double angleDeg = angleRad * 180.0 / CV_PI;
		angleDeg = fmod(angleDeg + 360, 180);
		// 计算允许的角度范围
		double minAngle = m_respectAngle - m_dSigmaAngle;
		double maxAngle = m_respectAngle + m_dSigmaAngle;
		//
		bool validAngle = false;
		if (m_respectAngle < m_dSigmaAngle) {
			// 处理接近 0° 的情况，例如 m_respectAngle = 2°，m_dSigmaAngle = 5°，则应该允许 (175° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg + 180 >= minAngle && angleDeg + 180 <= maxAngle);
		}
		else if (m_respectAngle > 180 - m_dSigmaAngle) {
			// 处理接近 180° 的情况，例如 m_respectAngle = 178°，m_dSigmaAngle = 5°，应该允许 (173° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg - 180 >= minAngle && angleDeg - 180 <= maxAngle);
		}
		else {
			// 普通情况
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle);
		}
		// 如果不符合角度要求，则跳过
		if (!validAngle) {
			continue;
		}
		//
		cv::Point2d vectorP21 = p2 - p1;
		vectorP21 *= 1. / norm(vectorP21);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			cv::Point2d vectorPi1 = points[i] - p1;
			double d = vectorPi1.y * vectorP21.x - vectorPi1.x * vectorP21.y;   //计算两个向量的cos值
			if (fabs(d) < m_dSigmaThre)   //fabs:浮点数 x 的绝对值。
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
		iterationnums++;
	}
}

void  InsDetectMETHole::RansacLineFilterWithRespectAngle(const vector<cv::Point>& points, vector<cv::Point>&vpdExceptPoints, int m_nMaxiterations, float m_dSigmaThre,
	float m_respectAngle, float m_dSigmaAngle)
{
	unsigned int n = points.size();
	if (n < 2) {
		return;
	}
	//
	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point>vpdTemp;
	//
	int iterationnums = 0;
	//
	vpdExceptPoints = points;
	//
	for (int k = 0; k < m_nMaxiterations * 4; k++)
	{
		if (iterationnums > m_nMaxiterations) {
			break;
		}
		//
		int i1 = 0, i2 = 0;
		while (i1 == i2)
		{
			i1 = random(n);
			i2 = random(n);
		}
		const cv::Point2d& p1 = points[i1];
		const cv::Point2d& p2 = points[i2];
		//只保留符合指定的角度范围的直线
		double dx = p2.x - p1.x;
		double dy = p2.y - p1.y;
		double angleRad = std::atan2(dy, dx);
		double angleDeg = angleRad * 180.0 / CV_PI;
		angleDeg = fmod(angleDeg + 360, 180);
		// 计算允许的角度范围
		double minAngle = m_respectAngle - m_dSigmaAngle;
		double maxAngle = m_respectAngle + m_dSigmaAngle;
		//
		bool validAngle = false;
		if (m_respectAngle < m_dSigmaAngle) {
			// 处理接近 0° 的情况，例如 m_respectAngle = 2°，m_dSigmaAngle = 5°，则应该允许 (175° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg + 180 >= minAngle && angleDeg + 180 <= maxAngle);
		}
		else if (m_respectAngle > 180 - m_dSigmaAngle) {
			// 处理接近 180° 的情况，例如 m_respectAngle = 178°，m_dSigmaAngle = 5°，应该允许 (173° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg - 180 >= minAngle && angleDeg - 180 <= maxAngle);
		}
		else {
			// 普通情况
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle);
		}
		// 如果不符合角度要求，则跳过
		if (!validAngle) {
			continue;
		}
		//
		cv::Point2d vectorP21 = p2 - p1;
		vectorP21 *= 1. / norm(vectorP21);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			cv::Point2d vectorPi1 = cv::Point2d(points[i].x, points[i].y)-p1;
			double d = vectorPi1.y * vectorP21.x - vectorPi1.x * vectorP21.y;   //计算两个向量的cos值
			if (fabs(d) < m_dSigmaThre)   //fabs:浮点数 x 的绝对值。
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
		iterationnums++;
	}
}



void  InsDetectMETHole::RansacLineFilterWithRespectAngle_insidepoints(const vector<cv::Point>& points, vector<cv::Point>&vpdInsidePoints, int m_nMaxiterations, float m_dSigmaThre,
	float m_respectAngle, float m_dSigmaAngle)
{
	unsigned int n = points.size();
	if (n < 2) {
		return;
	}
	//
	cv::RNG random;
	double bestScore = -1.;
	vector<cv::Point>vpdTemp;
	//
	int iterationnums = 0;
	//
	vpdTemp.clear();;
	//
	for (int k = 0; k < m_nMaxiterations * 4; k++)
	{
		if (iterationnums > m_nMaxiterations) {
			break;
		}
		//
		int i1 = 0, i2 = 0;
		while (i1 == i2)
		{
			i1 = random(n);
			i2 = random(n);
		}
		const cv::Point2d& p1 = points[i1];
		const cv::Point2d& p2 = points[i2];
		//只保留符合指定的角度范围的直线
		double dx = p2.x - p1.x;
		double dy = p2.y - p1.y;
		double angleRad = std::atan2(dy, dx);
		double angleDeg = angleRad * 180.0 / CV_PI;
		angleDeg = fmod(angleDeg + 360, 180);
		// 计算允许的角度范围
		double minAngle = m_respectAngle - m_dSigmaAngle;
		double maxAngle = m_respectAngle + m_dSigmaAngle;
		//
		bool validAngle = false;
		if (m_respectAngle < m_dSigmaAngle) {
			// 处理接近 0° 的情况，例如 m_respectAngle = 2°，m_dSigmaAngle = 5°，则应该允许 (175° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg + 180 >= minAngle && angleDeg + 180 <= maxAngle);
		}
		else if (m_respectAngle > 180 - m_dSigmaAngle) {
			// 处理接近 180° 的情况，例如 m_respectAngle = 178°，m_dSigmaAngle = 5°，应该允许 (173° ~ 185°) 内的角度
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle) ||
				(angleDeg - 180 >= minAngle && angleDeg - 180 <= maxAngle);
		}
		else {
			// 普通情况
			validAngle = (angleDeg >= minAngle && angleDeg <= maxAngle);
		}
		// 如果不符合角度要求，则跳过
		if (!validAngle) {
			continue;
		}
		//
		cv::Point2d vectorP21 = p2 - p1;
		vectorP21 *= 1. / norm(vectorP21);
		double score = 0;
		vpdTemp.clear();
		for (int i = 0; i < n; i++)
		{
			cv::Point2d vectorPi1 = cv::Point2d(points[i].x, points[i].y) - p1;
			double d = vectorPi1.y * vectorP21.x - vectorPi1.x * vectorP21.y;   //计算两个向量的cos值
			if (fabs(d) < m_dSigmaThre)   //fabs:浮点数 x 的绝对值。
			{
				score += 1;

				vpdTemp.push_back(points[i]);
			}
			else
			{
			}
		}
		if (score > bestScore)
		{
			bestScore = score;
			vpdInsidePoints = vpdTemp;
		}
		iterationnums++;
	}
}








//稳定版本:提取x方向gap的版本

bool InsDetectMETHole::countIntervalWidth(cv::Mat inputimage, int binarythresh, int areathresh, int pitchsize, double radiusreference, double angleReference,
	OUT InsLine&line1result, OUT InsLine&line2result, OUT cv::Point &point1result, OUT  cv::Point &point2result, OUT double& IntervalWidth,
	IN vector<cv::Point2d>& LossCenters_ins,IN vector<cv::Vec2i>& LossCenterLabels_ins,
	IN vector<cv::Point2d>& RightCenters_ins) {
	//
	int height = inputimage.rows;
	int width = inputimage.cols;
	//【1】分割并筛选出孔区域
	cv::Mat imagethresh;
	cv::threshold(inputimage, imagethresh, binarythresh, 255, cv::THRESH_BINARY_INV);
	TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
		imagethresh.rows, imagethresh.step, areathresh);
	//【2】提取孔的轮廓
	vector<vector<cv::Point>> contours;
	cv::findContours(imagethresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);


	//【3】取this->LossCenters_ins中，前后左右不是right的
	if (LossCenters_ins.size()<3) {
		return false;
	}
	vector<int> LossCenters_Flags;
	for (int i = 0; i < LossCenters_ins.size(); i++) {
		cv::Vec2i Labelnow = LossCenterLabels_ins[i];
		//
		cv::Vec2i label0{ Labelnow[0] - 1,Labelnow[1] - 1 };
		cv::Vec2i label1{ Labelnow[0] - 1,Labelnow[1] };
		cv::Vec2i label2{ Labelnow[0] - 1,Labelnow[1] + 1 };
		cv::Vec2i label3{ Labelnow[0] ,Labelnow[1] - 1 };
		cv::Vec2i label4{ Labelnow[0] ,Labelnow[1] + 1 };
		cv::Vec2i label5{ Labelnow[0] + 1,Labelnow[1] - 1 };
		cv::Vec2i label6{ Labelnow[0] + 1,Labelnow[1] };
		cv::Vec2i label7{ Labelnow[0] + 1,Labelnow[1] + 1 };
		//
		int count = 0;
		if (std::find(LossCenterLabels_ins.begin(),LossCenterLabels_ins.end(), label0) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(),LossCenterLabels_ins.end(), label1) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label2) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label3) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label4) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label5) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label6) != LossCenterLabels_ins.end()) {
			count++;
		}
		if (std::find(LossCenterLabels_ins.begin(), LossCenterLabels_ins.end(), label7) != LossCenterLabels_ins.end()) {
			count++;
		}
		//
		LossCenters_Flags.push_back(count);
	}
	//
	vector<int> counttemp(9);
	for (int i = 0; i < LossCenters_Flags.size(); i++) {
		counttemp[LossCenters_Flags[i]] ++;
	}
	int LossNearthre = 1;
	int counttemp_ = 0;
	for (int i = 8; i >= 2; i--) {
		counttemp_ += counttemp[i];
		if (counttemp_ >= width / (1.414*pitchsize) * 2) {
			LossNearthre = i-1;
			break;
		}
	}
	//
	vector<cv::Point2d > LossCenters_select;
	for (int i = 0; i <LossCenters_Flags.size(); i++) {
		if (LossCenters_Flags[i] > LossNearthre) {
			LossCenters_select.push_back(LossCenters_ins[i]);
		}
	}

	vector<cv::Point2d> vpdExceptPoints;
	RansacLineFilter(LossCenters_select, vpdExceptPoints, 10000, pitchsize*2);
	//LossCenters_fit中去除vpdExceptPoints
	vector<cv::Point2d>LossCenters_fit = LossCenters_select;
	for (int i = LossCenters_fit.size() - 1; i >= 0; i--) {
		for (auto& point: vpdExceptPoints) {
			if (distancepointpointpow(point, LossCenters_fit[i])<0.5) {
				LossCenters_fit.erase(LossCenters_fit.begin()+i);
			}
		}
	}

	//【6】gap区域外轮廓上的点拟合直线，为了获取上下移动的基准线
	InsLine line;
	fitLine2D_d(LossCenters_fit, line);
	////zhangyuandebug
	cv::Mat imagedisplay;
	cv::cvtColor(inputimage, imagedisplay, cv::COLOR_GRAY2BGR);
	DrawLineIns_color(imagedisplay, line, cv::Scalar(0, 255, 0));
	DrawCrosses(imagedisplay, RightCenters_ins,45,20, cv::Scalar(255, 0, 0),2);
	DrawCrosses(imagedisplay, LossCenters_select, 45, 20, cv::Scalar(0,255, 255),2);
	//【7】直线上移下移，直到和超过x个点距离较小
	vector<cv::Point2d> pointsnear;
	int countthre = 0.35*width / (1.414*pitchsize);
	//[1]获得上线
	int movepixel = 0;
	InsLine linetop = line;
	double rmssubtop = 0;
	while ((pointsnear.size() < countthre || rmssubtop > pitchsize*0.15)&& pointsnear.size() < countthre*2) {
		linetop = moveLineAlongPerpendicular_sub(line, movepixel);
		//
		pointsnear.clear();
		for (int i = 0; i < RightCenters_ins.size(); i++) {
			double dist = insmathobject.distancepointline(RightCenters_ins[i].x, RightCenters_ins[i].y, linetop);
			if (dist < pitchsize*0.5) {
				pointsnear.push_back(RightCenters_ins[i]);
			}
		}
		movepixel++;
		if (movepixel>=height/2) {
			IntervalWidth = 0;
			line1result = InsLine();
			line2result = InsLine();
			point1result = cv::Point();
			point2result = cv::Point();
			return false;
		}
		//
		if (pointsnear.size()>= countthre) {
			InsLine linetop__;
			fitLine2D_d(pointsnear, linetop__);
			//计算rms
			rmssubtop = 0;
			for (int j = 0; j < pointsnear.size(); j++) {
				rmssubtop += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linetop__),2);
			}
			rmssubtop = sqrt(rmssubtop /= pointsnear.size());

		}
	}
	//
	DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 125, 0),2);
	//
	movepixel = 0;
	fitLine2D_d(pointsnear, linetop);
	//linetop = moveLineAlongPerpendicular_sub(linetop, radiusreference);
	//[2]获得下线
	InsLine linebottom = line;
	double rmssubbottom = 0;
	pointsnear = {};
	while ((pointsnear.size() < countthre || rmssubbottom > pitchsize*0.15) && pointsnear.size() < countthre * 2) {
		linebottom = moveLineAlongPerpendicular_add(line, movepixel);
		//
		pointsnear.clear();
		for (int i = 0; i < RightCenters_ins.size(); i++) {
			double dist = insmathobject.distancepointline(RightCenters_ins[i].x, RightCenters_ins[i].y, linebottom);
			if (dist < pitchsize*0.5) {
				pointsnear.push_back(RightCenters_ins[i]);
			}
		}
		movepixel++;
		if (movepixel >= width / 2) {
			IntervalWidth = 0;
			line1result = InsLine();
			line2result = InsLine();
			point1result = cv::Point();
			point2result = cv::Point();
			return false;
		}
		//
		if (pointsnear.size() >= countthre) {
			InsLine linebottom__;
			fitLine2D_d(pointsnear, linebottom__);
			//计算rms
			rmssubbottom = 0;
			for (int j = 0; j < pointsnear.size();j++) {
				rmssubbottom += pow(insmathobject.distancepointline(pointsnear[j].x, pointsnear[j].y, linebottom__),2);
			}
			rmssubbottom = sqrt(rmssubbottom /= pointsnear.size());
		}
	}	
	//
	DrawCrosses(imagedisplay, pointsnear, 45, 20, cv::Scalar(0, 0, 125),2);
	//
	fitLine2D_d(pointsnear, linebottom);
	//linebottom = moveLineAlongPerpendicular_add(linebottom, radiusreference);

	//【8】整理结果
	double lineX, lineY;
	insmathobject.DistancePointLine(width / 2, height / 2, linetop, lineX, lineY);
	double lineX1, lineY1;
	//
	IntervalWidth = insmathobject.DistancePointLine(lineX, lineY, linebottom, lineX1, lineY1);
	line1result = linetop;
	line2result = linebottom;
	point1result = cv::Point(lineX, lineY);
	point2result = cv::Point(lineX1, lineY1);

	//zhangyuandebug
	DrawLineIns_color_thick(imagedisplay, line1result, cv::Scalar(0, 0, 255), 5);
	DrawLineIns_color_thick(imagedisplay, line2result, cv::Scalar(0, 0, 255), 5);
	cv::line(imagedisplay, cv::Point(lineX, lineY), cv::Point(lineX1, lineY1), cv::Scalar(0, 0, 255), 3);
	cv::putText(imagedisplay, "distance:" + to_string((double)IntervalWidth), cv::Point(lineX - 500, lineY - 500),
		cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);
	//



	return true;
}













void InsDetectMETHole::fitLine2D(const std::vector<cv::Point2d>& points, InsLine& lineresult)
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

void InsDetectMETHole::fitLine2D_i(const std::vector<cv::Point>& points, InsLine& lineresult)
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

void InsDetectMETHole::fitLine2D_d(const std::vector<cv::Point2d>& points, InsLine& lineresult)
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

void InsDetectMETHole::fitLine2D_d_fixedAngle(
	const std::vector<cv::Point2d>& points,
	double fixedAngleRad,
	InsLine& lineresult)
{
	CV_Assert(points.size() > 1);

	// 方向单位向量
	cv::Point2d dir(cos(fixedAngleRad), sin(fixedAngleRad));
	// 垂直方向（法向量）
	cv::Point2d normal(-dir.y, dir.x);

	// 所有点在法向量方向上的投影，求均值
	double totalProj = 0.0;
	for (const auto& pt : points)
	{
		totalProj += pt.x * normal.x + pt.y * normal.y;
	}
	double meanProj = totalProj / points.size();

	// 法向量方向 * 均值 = 拟合直线通过的一点
	cv::Point2d pointOnLine = normal * meanProj;

	// 用方向向量 dir 构造直线起止点
	double len = 1000.0; // 任意足够大的长度
	cv::Point2d pt1 = pointOnLine - dir * len;
	cv::Point2d pt2 = pointOnLine + dir * len;

	lineresult = InsLine(pt1, pt2);
}



// 计算两点之间的欧几里得距离
double InsDetectMETHole::calculateDistance(const cv::Point2d &p1, const cv::Point2d &p2) {
	return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// 计算中位数
double InsDetectMETHole::calculateMedian(vector<double> data) {
	sort(data.begin(), data.end());
	size_t n = data.size();
	if (n % 2 == 0) {
		return (data[n / 2 - 1] + data[n / 2]) / 2.0;
	}
	else {
		return data[n / 2];
	}
}



double InsDetectMETHole::normalizeRadian_0toPI(double radian) {
	// 1. 确保弧度在 [0, 2π] 范围内
	double twoPi = 2.0 * PI;
	radian = fmod(radian, twoPi); // 取模
	if (radian < 0) {
		radian += twoPi; // 保证是正值
	}

	// 2. 归一化到 [0, π]
	if (radian > PI) {
		radian -= PI;
	}

	return radian;
}



void InsDetectMETHole::sortPointsAndLinesByX(vector<cv::Point2d> &points, vector<InsLine> &lines) {
	if (points.size() != lines.size()) {
		// 确保points和lines大小一致
		return;
	}

	// 创建一个索引数组
	vector<int> indices(points.size());
	for (size_t i = 0; i < points.size(); ++i) {
		indices[i] = i;
	}

	// 按照x坐标对索引进行排序
	sort(indices.begin(), indices.end(), [&](int i, int j) {
		return points[i].x < points[j].x;
		});

	// 创建临时排序后的vector
	vector<cv::Point2d> sortedPoints(points.size());
	vector<InsLine> sortedLines(lines.size());

	// 根据排序后的索引重排points和lines
	for (size_t i = 0; i < indices.size(); ++i) {
		sortedPoints[i] = points[indices[i]];
		sortedLines[i] = lines[indices[i]];
	}

	// 将排序后的结果返回给原始vector
	points = sortedPoints;
	lines = sortedLines;
}




void InsDetectMETHole::sortPointsAndLinesByY(vector<cv::Point2d> &points, vector<InsLine> &lines) {
	if (points.size() != lines.size()) {
		// 确保points和lines大小一致
		return;
	}

	// 创建一个索引数组
	vector<int> indices(points.size());
	for (size_t i = 0; i < points.size(); ++i) {
		indices[i] = i;
	}

	// 按照y坐标对索引进行排序
	sort(indices.begin(), indices.end(), [&](int i, int j) {
		return points[i].y < points[j].y;
		});

	// 创建临时排序后的vector
	vector<cv::Point2d> sortedPoints(points.size());
	vector<InsLine> sortedLines(lines.size());

	// 根据排序后的索引重排points和lines
	for (size_t i = 0; i < indices.size(); ++i) {
		sortedPoints[i] = points[indices[i]];
		sortedLines[i] = lines[indices[i]];
	}

	// 将排序后的结果返回给原始vector
	points = sortedPoints;
	lines = sortedLines;
}



// 去掉异常点并补齐缺失点
vector<InsLine> InsDetectMETHole::processPoints(vector<cv::Point2d> &points, vector<InsLine>&lines, double tolerance, int headCount, int tailCount, double angle) {
	if (points.size()<2) return lines;
	
	//////zhangyuandebug
	//cv::Mat imagedisplay(9200, 16544, CV_8UC3, cv::Scalar(255, 255, 255));
	//for (size_t i = 0; i < lines.size() - 1; ++i) {
	//	DrawLineIns_color(imagedisplay, lines[i], cv::Scalar(255, 0, 0));
	//}



	// Step 1: 排序点集
	//【按x排序还是按y排序要考虑到angle】
	if (angle > halfPI*0.5 && angle < halfPI*1.5) {
		sortPointsAndLinesByY(points, lines);
	}
	else {
		sortPointsAndLinesByX(points, lines);
	}
	// Step 2: 计算理论间隔
	vector<double> distances;
	for (size_t i = 0; i < points.size() - 1; ++i) {
		distances.push_back(calculateDistance(points[i], points[i + 1]));
	}
	double theoreticalDistance = calculateMedian(distances);

	// Step 3: 去掉异常点
	vector<cv::Point2d> cleanedPoints;
	vector<InsLine> cleanedLines;
	//
	for (size_t i = 0; i < points.size() - 1; ++i) {
		double dist = distances[i];
		if (abs(dist - theoreticalDistance) <= tolerance) {
			if (cleanedPoints.size() != 0 && calculateDistance(points[i], cleanedPoints.back()) < 0.5) {
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i + 1]);
			}
			else if(cleanedPoints.size() == 0){
				cleanedPoints.push_back(points[i]); // 保留正常点
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i]);
				cleanedLines.push_back(lines[i + 1]);
			}
			else if (calculateDistance(points[i], cleanedPoints.back())> theoreticalDistance) {
				cleanedPoints.push_back(points[i]); // 保留正常点
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i]);
				cleanedLines.push_back(lines[i + 1]);
			}
		}
		else {
			int stop = 1;
		}
	}

	if (cleanedPoints.size() < 1) {
		return {};
	}



	////zhangyuandebug
	//for (size_t i = 0; i < cleanedPoints.size() - 1; ++i) {
	//	DrawLineIns_color(imagedisplay, cleanedLines[i], cv::Scalar(0, 0, 255));
	//}



	// Step 4: 补齐缺失点
	vector<cv::Point2d> result;
	vector<InsLine> lineresult;

	for (size_t i = 0; i < cleanedPoints.size() - 1; ++i) {
		result.push_back(cleanedPoints[i]);
		lineresult.push_back(cleanedLines[i]);

		cv::Point2d start = cleanedPoints[i];
		cv::Point2d end = cleanedPoints[i + 1];

		// 计算方向向量
		double dx = (end.x - start.x) / calculateDistance(start, end);
		double dy = (end.y - start.y) / calculateDistance(start, end);

		// 补齐缺失点
		double distance = calculateDistance(start, end);
		while (distance  > theoreticalDistance*2- tolerance ) {
			start.x += theoreticalDistance * dx;
			start.y += theoreticalDistance * dy;
			result.push_back(start);
			//
			lineresult.push_back(InsLine(start, angle));
			distance = calculateDistance(start, end);

			////zhangyuandebug
			//DrawLineIns_color(imagedisplay, InsLine(start, angle), cv::Scalar(0, 255, 0));
		}
	}
	result.push_back(cleanedPoints.back()); // 加入最后一个点
	lineresult.push_back(cleanedLines.back());



	////zhangyuandebug
	//for (size_t i = 0; i < cleanedPoints.size() - 1; ++i) {
	//	DrawLineIns_color(imagedisplay, cleanedLines[i], cv::Scalar(0, 255, 0));
	//}



	// Step 5: 在头尾补点
	vector<InsLine> finalResult;
	// 计算方向向量
	double dx = (result.back().x - result.front().x) / calculateDistance(result.front(), result.back());
	double dy = (result.back().y - result.front().y) / calculateDistance(result.front(), result.back());
	
	
	// 补头部
	cv::Point2d firstPoint = result[0];
	cv::Point2d directionToFirst = { theoreticalDistance, theoreticalDistance };
	for (int i = 1; i <= headCount; ++i) {
		InsLine line(cv::Point2d(firstPoint.x - i * directionToFirst.x*dx, firstPoint.y - i * directionToFirst.y*dy), angle);
		finalResult.push_back(line);
	}

	//// 加入中间点
	finalResult.insert(finalResult.end(), lineresult.begin(), lineresult.end());



	// 补尾部
	cv::Point2d lastPoint = result.back();
	cv::Point2d directionToLast = { theoreticalDistance, theoreticalDistance };
	for (int i = 1; i <= tailCount; ++i) {
		//
		InsLine line(cv::Point2d(lastPoint.x + i * directionToLast.x*dx, lastPoint.y + i * directionToLast.y*dy), angle);
		finalResult.push_back(line);
	}

	return finalResult;
}



 void InsDetectMETHole::filterPointsBetweenLines(
	 const std::vector<cv::Point>& points,
	 const InsLine& line1, const InsLine& line2,
	 double threshold, // 设定点到直线的最小距离
	 std::vector<cv::Point>& filteredPoints)
 {
	 filteredPoints.clear();

	 // 计算直线的方向向量
	 cv::Point2d V1(cos(line1.angle), sin(line1.angle));
	 cv::Point2d V2(cos(line2.angle), sin(line2.angle));

	 // 计算直线的标准方程 Ax + By + C = 0 参数
	 double A1 = V1.y, B1 = -V1.x, C1 = -(A1 * line1.start.x + B1 * line1.start.y);
	 double A2 = V2.y, B2 = -V2.x, C2 = -(A2 * line2.start.x + B2 * line2.start.y);

	 for (const auto& point : points) {
		 // 计算点到两条直线的垂直距离
		 double d1 = std::abs(A1 * point.x + B1 * point.y + C1) / std::sqrt(A1 * A1 + B1 * B1);
		 double d2 = std::abs(A2 * point.x + B2 * point.y + C2) / std::sqrt(A2 * A2 + B2 * B2);

		 // 计算点在直线哪一侧（使用叉乘）
		 double cross1 = (point.x - line1.start.x) * V1.y - (point.y - line1.start.y) * V1.x;
		 double cross2 = (point.x - line2.start.x) * V2.y - (point.y - line2.start.y) * V2.x;

		 // 确保点在两条直线之间，并且距离都大于 threshold
		 if (cross1 * cross2 < 0 && d1 > threshold && d2 > threshold) {
			 filteredPoints.push_back(point);
		 }
	 }
 }




vector<InsLine> InsDetectMETHole::processPoints(vector<cv::Point> &points_holecenters, vector<cv::Point2d> &points, vector<InsLine>&lines, double tolerance, int headCount, int tailCount, double angle) {
	if (points.size() < 2) return lines;

	//////zhangyuandebug
	//cv::Mat imagedisplay(9200, 16544, CV_8UC3, cv::Scalar(255, 255, 255));
	//for (size_t i = 0; i < lines.size() - 1; ++i) {
	//	DrawLineIns_color(imagedisplay, lines[i], cv::Scalar(255, 0, 0));
	//}
	//DrawCrosses_i(imagedisplay, points_holecenters,45,20, cv::Scalar(255, 255, 0),1);


	// Step 1: 排序点集
	//【按x排序还是按y排序要考虑到angle】
	if (angle > halfPI*0.5 && angle < halfPI*1.5) {
		sortPointsAndLinesByY(points, lines);
	}
	else {
		sortPointsAndLinesByX(points, lines);
	}
	// Step 2: 计算理论间隔
	vector<double> distances;
	for (size_t i = 0; i < points.size() - 1; ++i) {
		distances.push_back(calculateDistance(points[i], points[i + 1]));
	}
	double theoreticalDistance = calculateMedian(distances);

	// Step 3: 去掉异常点
	vector<cv::Point2d> cleanedPoints;
	vector<InsLine> cleanedLines;
	//
	for (size_t i = 0; i < points.size() - 1; ++i) {
		double dist = distances[i];
		if (abs(dist - theoreticalDistance) <= tolerance) {
			if (cleanedPoints.size() != 0 && calculateDistance(points[i], cleanedPoints.back()) < 0.5) {
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i + 1]);
			}
			else if (cleanedPoints.size() == 0) {
				cleanedPoints.push_back(points[i]); // 保留正常点
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i]);
				cleanedLines.push_back(lines[i + 1]);
			}
			else if (calculateDistance(points[i], cleanedPoints.back()) > theoreticalDistance) {
				cleanedPoints.push_back(points[i]); // 保留正常点
				cleanedPoints.push_back(points[i + 1]); // 保留正常点
				cleanedLines.push_back(lines[i]);
				cleanedLines.push_back(lines[i + 1]);
			}
		}
		else {
			int stop = 1;
		}
	}

	if (cleanedPoints.size() < 1) {
		return {};
	}



	////zhangyuandebug
	//for (size_t i = 0; i < cleanedPoints.size() - 1; ++i) {
	//	DrawLineIns_color(imagedisplay, cleanedLines[i], cv::Scalar(0, 0, 255));
	//}



	// Step 4: 补齐缺失点
	vector<cv::Point2d> result;
	vector<InsLine> lineresult;

	for (size_t i = 0; i < cleanedPoints.size() - 1; ++i) {
		result.push_back(cleanedPoints[i]);
		lineresult.push_back(cleanedLines[i]);

		cv::Point2d start = cleanedPoints[i];
		cv::Point2d end = cleanedPoints[i + 1];

		// 计算方向向量
		double dx = (end.x - start.x) / calculateDistance(start, end);
		double dy = (end.y - start.y) / calculateDistance(start, end);

		// 补齐缺失点
		double distance = calculateDistance(start, end);
		if (distance > theoreticalDistance*1.5) {
			double filllinesnum = distance / theoreticalDistance;
			double angle_temp = 0.5*(cleanedLines[i].angle + cleanedLines[i + 1].angle);
			//判断向上取整还是向下取整
			//[向上取整的情况]
			int filllinesnum_up = ceil(filllinesnum);
			vector<cv::Point2d> result_up;
			vector<InsLine> intelines_up;
			double theoreticalDistance_temp_up = distance / filllinesnum_up;
			cv::Point start_up = start;
			for (int k = 0; k < filllinesnum_up - 1; k++) {
				start_up.x += theoreticalDistance_temp_up * dx;
				start_up.y += theoreticalDistance_temp_up * dy;
				//
				result_up.push_back(start_up);
				//
				intelines_up.push_back(InsLine(start_up, angle_temp));
				//
				//DrawLineIns_color(imagedisplay, InsLine(start_up, angle_temp), cv::Scalar(0, 125, 0));
			}


			//[向下取整的情况]
			int filllinesnum_down = floor(filllinesnum);
			vector<cv::Point2d> result_down;
			vector<InsLine> intelines_down;
			double theoreticalDistance_temp_down = distance / filllinesnum_down;
			cv::Point start_down = start;
			for (int k = 0; k < filllinesnum_down - 1; k++) {
				start_down.x += theoreticalDistance_temp_down * dx;
				start_down.y += theoreticalDistance_temp_down * dy;
				//
				result_down.push_back(start_down);
				//
				intelines_down.push_back(InsLine(start_down, angle_temp));
				////
				//DrawLineIns_color(imagedisplay, InsLine(start_down, angle_temp), cv::Scalar(0, 0, 125));
			}


			//cleanedLines[i]和cleanedLines[i+1]之间的点
			std::vector<cv::Point> filteredPoints;
			filterPointsBetweenLines(points_holecenters, InsLine(cleanedLines[i].start, angle_temp), InsLine(cleanedLines[i+1].start, angle_temp), theoreticalDistance*0.25, filteredPoints);
			////DrawCrosses_i(imagedisplay, filteredPoints, 45, 20, cv::Scalar(0, 0, 255), 1);
			//判断以向上取整为准还是以向下取整为准
			double distance_up = 0;
			double distance_down = 0;
			for (int k = 0; k < filteredPoints.size();k++) {
				//[1]
				double dist_up_min = MaxDouble;
				for (int j = 0; j < intelines_up.size(); j++) {
					double dist = insmathobject.distancepointline(filteredPoints[k].x, filteredPoints[k].y, intelines_up[j]);
					if (dist< dist_up_min) {
						dist_up_min = dist;
					}
				}
				distance_up += dist_up_min;
				//[2]
				double dist_down_min = MaxDouble;
				for (int j = 0; j < intelines_down.size(); j++) {
					double dist = insmathobject.distancepointline(filteredPoints[k].x, filteredPoints[k].y, intelines_down[j]);
					if (dist < dist_down_min) {
						dist_down_min = dist;
					}
				}
				distance_down += dist_down_min;
			}
			//
			if (distance_up< distance_down) {
				result.insert(result.end(), result_up.begin(), result_up.end());
				lineresult.insert(lineresult.end(), intelines_up.begin(), intelines_up.end());

				/////
				//for (size_t m = 0; m < intelines_up.size(); ++m) {
				//	DrawLineIns_color(imagedisplay, intelines_up[m], cv::Scalar(0, 0, 255));
				//}

			}
			else{
				result.insert(result.end(), result_down.begin(), result_down.end());
				lineresult.insert(lineresult.end(), intelines_down.begin(), intelines_down.end());


				/////
				//for (size_t m = 0; m < intelines_down.size(); ++m) {
				//	DrawLineIns_color(imagedisplay, intelines_down[m], cv::Scalar(0, 0, 255));
				//}
			}
		}
	}
	result.push_back(cleanedPoints.back()); // 加入最后一个点
	lineresult.push_back(cleanedLines.back());



	// Step 5: 在头尾补点
	vector<InsLine> finalResult;
	// 计算方向向量
	double dx = (result.back().x - result.front().x) / calculateDistance(result.front(), result.back());
	double dy = (result.back().y - result.front().y) / calculateDistance(result.front(), result.back());


	// 补头部
	cv::Point2d firstPoint = result[0];
	cv::Point2d directionToFirst = { theoreticalDistance, theoreticalDistance };
	for (int i = 1; i <= headCount; ++i) {
		InsLine line(cv::Point2d(firstPoint.x - i * directionToFirst.x*dx, firstPoint.y - i * directionToFirst.y*dy), angle);
		finalResult.push_back(line);
	}

	//// 加入中间点
	finalResult.insert(finalResult.end(), lineresult.begin(), lineresult.end());



	////zhangyuantest
	//return finalResult;



	// 补尾部
	cv::Point2d lastPoint = result.back();
	cv::Point2d directionToLast = { theoreticalDistance, theoreticalDistance };
	for (int i = 1; i <= tailCount; ++i) {
		//
		InsLine line(cv::Point2d(lastPoint.x + i * directionToLast.x*dx, lastPoint.y + i * directionToLast.y*dy), angle);
		finalResult.push_back(line);
	}

	return finalResult;
}







bool InsDetectMETHole::FitCircleWithLeastSquare(vector<cv::Point> pdPoints, cv::Point2d& pdCenter, double& dRadius)
{
	int count = pdPoints.size();
	if (count < 3) {
		return false;
	}
	double X1 = 0.0;
	double Y1 = 0.0;
	double X2 = 0.0;
	double Y2 = 0.0;
	double X3 = 0.0;
	double Y3 = 0.0;
	double X1Y1 = 0.0;
	double X1Y2 = 0.0;
	double X2Y1 = 0.0;

	cv::Rect rect = cv::boundingRect(pdPoints);
	for (cv::Point& p : pdPoints) {
		p.x -= rect.x;
		p.y -= rect.y;
	}


	for (cv::Point p : pdPoints)
	{
		float px = 1.0*p.x;
		float py = 1.0*p.y;
		//
		X1 += px;
		Y1 += py;
		X2 += px * px;
		Y2 += py * py;
		X3 += px * px * px;
		Y3 += py * py * py;
		X1Y1 += px * py;
		X1Y2 += px * py * py;
		X2Y1 += px * px * py;
	}


	//
	double C = count * X2 - X1 * X1;
	double D = count * X1Y1 - X1 * Y1;
	double E = count * X3 + count * X1Y2 - (X2 + Y2) * X1;
	double G = count * Y2 - Y1 * Y1;
	double H = count * X2Y1 + count * Y3 - (X2 + Y2) * Y1;
	double a = (H * D - E * G) / (C * G - D * D);
	double b = (H * C - E * D) / (D * D - G * C);
	double c = -(a * X1 + b * Y1 + X2 + Y2) / count;


	//
	double A = a / (-2);
	double B = b / (-2);
	double R = double(sqrt(a * a + b * b - 4 * c) / 2);
	pdCenter.x = A ;
	pdCenter.y = B ;
	pdCenter.x += rect.x;
	pdCenter.y += rect.y;
	dRadius = R;
	return true;
}





//////////////////////计算最大内接圆
double pointPolygonTestzy(std::vector<cv::Point>& contour, cv::Point pt, bool measureDist) {
	double result = 0;
	int total = contour.size();
	int counter = 0;

	// 保证轮廓是至少三个点（即一个有效的多边形）
	if (total < 3) return 0;

	bool is_float = false; // 暂时设为 false，因为我们没有使用浮动点的 cv::Mat
	double min_dist_num = FLT_MAX, min_dist_denom = 1;
	cv::Point ip = { int(std::round(pt.x)), int(std::round(pt.y)) };

	bool isInside = false;

	// 判断点是否在多边形内并计算距离
	for (int i = 0; i < total; ++i) {
		cv::Point v0 = contour[i];
		cv::Point v = contour[(i + 1) % total];  // 连接到第一个点

		if (!measureDist) {
			double dist = (double)(pt.y - v0.y) * (v.x - v0.x) - (double)(pt.x - v0.x) * (v.y - v0.y);
			if (dist == 0)
				return 0;
			if (v.y < v0.y)
				dist = -dist;
			counter += dist > 0;
		}
		else {
			double dx, dy, dx1, dy1, dx2, dy2, dist_num, dist_denom = 1;

			dx = v.x - v0.x; dy = v.y - v0.y;
			dx1 = pt.x - v0.x; dy1 = pt.y - v0.y;
			dx2 = pt.x - v.x; dy2 = pt.y - v.y;

			if (dx1*dx + dy1 * dy <= 0)
				dist_num = dx1 * dx1 + dy1 * dy1;
			else if (dx2*dx + dy2 * dy >= 0)
				dist_num = dx2 * dx2 + dy2 * dy2;
			else {
				dist_num = (dy1*dx - dx1 * dy);
				dist_num *= dist_num;
				dist_denom = dx * dx + dy * dy;
			}

			if (dist_num * min_dist_denom < min_dist_num * dist_denom) {
				min_dist_num = dist_num;
				min_dist_denom = dist_denom;
				if (min_dist_num == 0)
					break;
			}

			if ((v0.y <= pt.y && v.y <= pt.y) ||
				(v0.y > pt.y && v.y > pt.y) ||
				(v0.x < pt.x && v.x < pt.x))
				continue;

			dist_num = dy1 * dx - dx1 * dy;
			if (dy < 0)
				dist_num = -dist_num;
			counter += dist_num > 0;
		}
	}

	if (measureDist) {
		result = std::sqrt(min_dist_num / min_dist_denom);
		if (counter % 2 == 0)
			result = -result;
	}
	else {
		result = counter % 2 == 0 ? -1 : 1;
	}

	return result;
}

double pointPolygonTestzy(std::vector<cv::Point>& contour, cv::Point pt) {
	double result = 0;
	int total = contour.size();
	int counter = 0;

	// 保证轮廓是至少三个点（即一个有效的多边形）
	if (total < 3) return 0;

	bool is_float = false; // 暂时设为 false，因为我们没有使用浮动点的 cv::Mat
	double min_dist_num = FLT_MAX, min_dist_denom = 1;
	cv::Point ip = { int(std::round(pt.x)), int(std::round(pt.y)) };

	bool isInside = false;

	// 判断点是否在多边形内并计算距离
	for (int i = 0; i < total; ++i) {
		cv::Point v0 = contour[i];
		cv::Point v = contour[(i + 1) % total];  // 连接到第一个点
	   //
		double dx, dy, dx1, dy1, dx2, dy2, dist_num, dist_denom = 1;

		dx = v.x - v0.x; dy = v.y - v0.y;
		dx1 = pt.x - v0.x; dy1 = pt.y - v0.y;
		dx2 = pt.x - v.x; dy2 = pt.y - v.y;

		if (dx1*dx + dy1 * dy <= 0)
			dist_num = dx1 * dx1 + dy1 * dy1;
		else if (dx2*dx + dy2 * dy >= 0)
			dist_num = dx2 * dx2 + dy2 * dy2;
		else {
			dist_num = (dy1*dx - dx1 * dy);
			dist_num *= dist_num;
			dist_denom = dx * dx + dy * dy;
		}

		if (dist_num * min_dist_denom < min_dist_num * dist_denom) {
			min_dist_num = dist_num;
			min_dist_denom = dist_denom;
			if (min_dist_num == 0)
				break;
		}

		if ((v0.y <= pt.y && v.y <= pt.y) ||
			(v0.y > pt.y && v.y > pt.y) ||
			(v0.x < pt.x && v.x < pt.x))
			continue;

		dist_num = dy1 * dx - dx1 * dy;
		if (dy < 0)
			dist_num = -dist_num;
		counter += dist_num > 0;
	}
	//
	result = std::sqrt(min_dist_num / min_dist_denom);
	if (counter % 2 == 0) {

		result = -result;
	}

	return result;
}


InsCircle InsDetectMETHole::countmaxcircle(vector<cv::Point>& contour) {
	//计算轮廓的最小外接矩形
	cv::Rect rect = boundingRect(contour);
	//
	cv::Mat  dist = cv::Mat::zeros(cv::Size(rect.x + rect.width + 2, rect.y + rect.height + 2), CV_32F);		//定义一个Mat对象，存放原图中每个点到该轮廓的距离，为浮点型数据
	int height = dist.rows;
	int width = dist.cols;
	//																								//遍历每个点，计算该点到轮廓距离
	for (int row = rect.y; row < height; row++) {
		float* data = dist.ptr<float>(row);
		for (int col = rect.x; col < width; col++) {
			//通过点多边形检测计算获得点到轮廓距离，并存放至dist中
			//data[col] = cv::pointPolygonTest(contour, cv::Point(col, row), true);
			data[col] = pointPolygonTestzy(contour, cv::Point(col, row));

		}
	}
	//计算dist中，最大值和最小值，以及其位置坐标
	double minVal, maxVal;
	cv::Point maxloc, minloc;
	minMaxLoc(dist, &minVal, &maxVal, &minloc, &maxloc);
	return InsCircle(cv::Point2f(maxloc.x, maxloc.y), abs(maxVal));
}





int InsDetectMETHole::TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return 0;
	if ((Width <= 0) || (Height <= 0))							return 0;
	if (Channel != 1)											return 0;
	int Status = 1;

	if (Dest != Src)
		memcpy(Dest, Src, Height * Stride * sizeof(unsigned char));
	if ((Amount == 0) || (Amount == 1))		//	无需处理的
	{
		Status = 1;
	}
	else
	{
		int StartPos = 0, EndPos = 0;
		unsigned short *GrowQueueX = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned short *GrowQueueY = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned char *MagicFlag = (unsigned char *)calloc(Height * Stride, sizeof(unsigned char));
		if ((GrowQueueX == NULL) || (GrowQueueY == NULL) || (MagicFlag == NULL))
		{
			Status = 0;
			//
			if (GrowQueueX != NULL)	std::free(GrowQueueX);
			if (GrowQueueY != NULL)std::free(GrowQueueY);
			if (MagicFlag != NULL)	std::free(MagicFlag);
		}
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePS = Src + Y * Stride;
			unsigned char *LinePM = MagicFlag + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				//	是个特征点，而且这个点之前还没有被处理过
				if ((LinePS[X] == 255) && (LinePM[X] == 0))
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					//	标记这个点被处理过了
					LinePM[X] = 1;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];			//	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int Left = CurrentX - 1, Right = CurrentX + 1;	//	8邻域象素的坐标
						int Top = CurrentY - 1, Bottom = CurrentY + 1;
						if (Top >= 0)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Top * Stride + Left;			//	左上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;					//	这一点处理过了，这个算法其实就是区域生长非递归程序的变异
								}
							}
							int Index = Top * Stride + CurrentX;			//	上
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Top;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Top * Stride + Right;			//	右上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;
								}
							}
						}

						if (Left >= 0)										//	左
						{
							int Index = CurrentY * Stride + Left;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Left;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Right < Width)									//	右
						{
							int Index = CurrentY * Stride + Right;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Right;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Bottom < Height)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Bottom * Stride + Left;				//	左下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
							int Index = Bottom * Stride + CurrentX;				//	下
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Bottom;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Bottom * Stride + Right;			//	右下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
						}
						StartPos++;
					}
					//	EndPos表示的就是连续的特征点数量，如果小于设定的值，则把这些特征点赋值为非特征点
					if (EndPos <= Amount)
					{
						for (int K = 0; K <= EndPos; K++)
						{
							Dest[GrowQueueY[K] * Stride + GrowQueueX[K]] = 0;
						}
					}
				}
			}
		}
		//FreeMemroy:
		if (GrowQueueX != NULL)	std::free(GrowQueueX);
		if (GrowQueueY != NULL)	std::free(GrowQueueY);
		if (MagicFlag != NULL)	std::free(MagicFlag);
	}
	return Status;
}




////////////////////计算最小外接圆函数
float InsDetectMETHole::distance(const cv::Point& p1, const  cv::Point& p2) {
	return std::sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// 计算通过 2 个点的圆心和半径
InsCircle InsDetectMETHole::circleFrom2Points(const cv::Point& p1, const cv::Point& p2) {
	cv::Point2f center((p1.x + p2.x) / 2, (p1.y + p2.y) / 2);
	float radius = distance(p1, p2) / 2;
	return InsCircle(center, radius);
}

// 计算通过 3 个点的圆心和半径
InsCircle InsDetectMETHole::circleFrom3Points(const  cv::Point& p1, const  cv::Point& p2, const  cv::Point& p3) {
	float d = 2 * (p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y));

	float ux = ((p1.x * p1.x + p1.y * p1.y) * (p2.y - p3.y) + (p2.x * p2.x + p2.y * p2.y) * (p3.y - p1.y) + (p3.x * p3.x + p3.y * p3.y) * (p1.y - p2.y)) / d;
	float uy = ((p1.x * p1.x + p1.y * p1.y) * (p3.x - p2.x) + (p2.x * p2.x + p2.y * p2.y) * (p1.x - p3.x) + (p3.x * p3.x + p3.y * p3.y) * (p2.x - p1.x)) / d;

	cv::Point2f center(ux, uy);
	float radius = distance(center, p1);
	return InsCircle(center, radius);
}

// 检查一个点是否在圆内
bool InsDetectMETHole::isPointInsideCircle(const cv::Point& p, const cv::Point2f& center, float radius) {
	return distance(p, center) <= radius + 1e-6; // 使用一个小的容差值
}

// Welzl's 算法递归求解最小外接圆
InsCircle InsDetectMETHole::welzl(std::vector<cv::Point>& points, std::vector<cv::Point>& boundaryPoints) {
	// 基本情况：如果没有更多的点，或已经选择了 3 个点
	if (points.empty() || boundaryPoints.size() == 3) {
		if (boundaryPoints.size() == 0) {
			return { cv::Point2f(0, 0), 0 }; // 空集，返回无效圆
		}
		else if (boundaryPoints.size() == 1) {
			return { boundaryPoints[0], 0 }; // 单点，返回半径为 0 的圆
		}
		else if (boundaryPoints.size() == 2) {
			return circleFrom2Points(boundaryPoints[0], boundaryPoints[1]); // 2 点确定圆
		}
		else {
			return circleFrom3Points(boundaryPoints[0], boundaryPoints[1], boundaryPoints[2]); // 3 点确定圆
		}
	}

	// 随机选择一个点
    cv:: Point p = points.back();
	points.pop_back();

	// 递归求解最小外接圆
	auto circle = welzl(points, boundaryPoints);

	// 如果当前点在圆内，返回当前圆
	if (isPointInsideCircle(p, circle.center, circle.radius)) {
		points.push_back(p); // 恢复点
		return circle;
	}

	// 否则，将当前点加入边界，重新计算最小外接圆
	boundaryPoints.push_back(p);
	circle = welzl(points, boundaryPoints);
	boundaryPoints.pop_back(); // 恢复边界
	points.push_back(p); // 恢复点
	return circle;
}




InsCircle InsDetectMETHole::findMinEnclosingCircle(std::vector<cv::Point>& points) {
	//// 打乱输入点集
	//std::random_shuffle(points.begin(), points.end());
	// 使用 Welzl's 算法计算最小外接圆
	std::vector<cv::Point> boundaryPoints;
	return welzl(points, boundaryPoints);
}




/////////////////测距

std::vector<cv::Point> InsDetectMETHole::points_RotatedRecti(cv::RotatedRect rect) {
	std::vector<cv::Point> Points(4);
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

// 获取与直线垂直的单位向量
cv::Point2d InsDetectMETHole::getPerpendicularDirection(double angle) {
	double perpAngle = angle + halfPI;  // 垂直方向角度 = 角度 + 90度
	return cv::Point2d(cos(perpAngle), sin(perpAngle));  // 计算单位向量
}

// 沿着垂直方向平移直线n个像素
InsLine InsDetectMETHole::moveLineAlongPerpendicular_add(InsLine& line, double n) {
	InsLine result;
	cv::Point2d perpDirection = getPerpendicularDirection(line.angle);  // 获取垂直方向的单位向量
	result.start.x = line.start.x + perpDirection.x * n;
	result.start.y = line.start.y + perpDirection.y * n;
	result.angle = line.angle;
	return result;
}

// 沿着垂直方向平移直线n个像素
InsLine InsDetectMETHole::moveLineAlongPerpendicular_sub(InsLine& line, double n) {
	InsLine result;
	cv::Point2d perpDirection = getPerpendicularDirection(line.angle);  // 获取垂直方向的单位向量
	result.start.x = line.start.x - perpDirection.x * n;
	result.start.y = line.start.y - perpDirection.y * n;
	result.angle = line.angle;
	return result;
}


