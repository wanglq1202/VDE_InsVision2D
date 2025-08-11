#include"pch.h"
//#include"InsFitCylinder.h"
//
//
//
//
////
//FittingCylinder::FittingCylinder()
//{
//	this-> m_dDistanceThreshold = 0.01;
//	this->m_nMaxiterations = 3000;
//	this->m_nMaxPointNum = 3000;
//	this->m_nFittingType = 0;
//}
//
//
//
//
//
////参数设置
//bool FittingCylinder::SetParameters(vector<cv::Point3d>& points, ParamNamesFittingCylinder param)
//{
//	this->m_dDistanceThreshold = param.DistanceThreshold;
//	this->m_nMaxiterations = param.Maxiterations;
//	this->m_nMaxPointNum = param.MaxPointNum;
//	this->m_nFittingType = param.FittingType;
//	//
//	PointsInput = points;
//	PointsInputNums = points.size();
//	//
//	return true;
//}
//
//
//
//
//
//bool FittingCylinder::fiterror() {
//	Distances.clear();
//	RMS = -1;
//	for (int i = 0; i < PointsInput.size(); i++) {
//		Distances.push_back(-1);
//	}
//	cylinderresult = InsCylinder3D();
//	return false;
//}
//
//
//
//
//bool FittingCylinder::fitCylinderpcl(pcl::PointCloud<pcl::PointXYZ>::Ptr points, InsCylinder3D& result, int pointsnumthre,int Maxiterations,double DistanceThreshold) {
//	//【1】pcl点云数据下采样
//	pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_down(new pcl::PointCloud<pcl::PointXYZ>);
//	if (points->points.size() <= pointsnumthre) {
//		cloud_down = points;
//	}
//	else {
//		pcl::VoxelGrid<pcl::PointXYZ> sor;
//		sor.setInputCloud(points);        // 设置输入点云
//		//
//		float leaf_size = 0.15f;
//		sor.setLeafSize(leaf_size, leaf_size, leaf_size);
//		sor.filter(*cloud_down);
//		//
//		while (cloud_down->points.size() > pointsnumthre) {
//			leaf_size *= 1.2f;// 增大体素大小
//			sor.setLeafSize(leaf_size, leaf_size, leaf_size);
//			sor.filter(*cloud_down);
//		}
//		//
//		cloud_down->width = cloud_down->points.size();
//		cloud_down->height = 1;  // 无序点云
//		cloud_down->is_dense = false;
//	}
//
//
//
//
//	// 【2】第一轮点云拟合
//	// 开始圆柱拟合
//	pcl::NormalEstimation<pcl::PointXYZ, pcl::Normal> ne;
//	pcl::PointCloud<pcl::Normal>::Ptr cloud_normals(new pcl::PointCloud<pcl::Normal>);
//	pcl::search::KdTree<pcl::PointXYZ>::Ptr tree(new pcl::search::KdTree<pcl::PointXYZ>);
//	ne.setSearchMethod(tree);
//	ne.setInputCloud(cloud_down);
//	ne.setKSearch(50);
//	ne.compute(*cloud_normals);
//	// 创建分割对象用于圆柱拟合
//	pcl::SACSegmentationFromNormals<pcl::PointXYZ, pcl::Normal> seg;
//	seg.setOptimizeCoefficients(true);
//	seg.setModelType(pcl::SACMODEL_CYLINDER);
//	seg.setMethodType(pcl::SAC_LMEDS);
//	seg.setNormalDistanceWeight(0.1);
//	seg.setMaxIterations(Maxiterations*0.2);
//	seg.setDistanceThreshold(DistanceThreshold*2);
//	seg.setRadiusLimits(0, 10000);  // 你可以调整此值
//	seg.setInputCloud(cloud_down);
//	seg.setInputNormals(cloud_normals);
//	// 拟合结果
//	pcl::ModelCoefficients::Ptr coefficients_cylinder(new pcl::ModelCoefficients);
//	pcl::PointIndices::Ptr inliers_cylinder(new pcl::PointIndices);
//	seg.segment(*inliers_cylinder, *coefficients_cylinder);
//
//	if (inliers_cylinder->indices.size() == 0) {
//		return false;
//	}
//	else {
//		result.axispoint = cv::Point3d(coefficients_cylinder->values[0],
//			coefficients_cylinder->values[1],
//			coefficients_cylinder->values[2]);
//		result.axisdirection = cv::Point3d(coefficients_cylinder->values[3],
//			coefficients_cylinder->values[4],
//			coefficients_cylinder->values[5]);
//		result.radius = coefficients_cylinder->values[6];
//	}
//	//std::cout << "Cylinder coefficients——00: " << *coefficients_cylinder << std::endl;
//	// 【3】第二轮点云拟合
//	seg.setMaxIterations(Maxiterations);
//	seg.setDistanceThreshold(DistanceThreshold);
//	seg.setRadiusLimits(cv::max(coefficients_cylinder->values[6] * 0.8, coefficients_cylinder->values[6] - 5.0),
//		cv::min(coefficients_cylinder->values[6] * 1.2, coefficients_cylinder->values[6] + 5.0));  // 你可以调整此值
//	seg.setMethodType(pcl::SAC_LMEDS);
//	//
//	coefficients_cylinder = pcl::ModelCoefficients::Ptr(new pcl::ModelCoefficients);
//	inliers_cylinder = pcl::PointIndices::Ptr(new pcl::PointIndices);
//	seg.segment(*inliers_cylinder, *coefficients_cylinder);
//	if (inliers_cylinder->indices.size() == 0) {
//		return true;
//	}
//	else {
//		result.axispoint = cv::Point3d(coefficients_cylinder->values[0],
//			coefficients_cylinder->values[1],
//			coefficients_cylinder->values[2]);
//		result.axisdirection = cv::Point3d(coefficients_cylinder->values[3],
//			coefficients_cylinder->values[4],
//			coefficients_cylinder->values[5]);
//		result.radius = coefficients_cylinder->values[6];
//		return true;
//	}
//}
//
//
//
//
//// 计算圆柱的最小二乘法拟合
//bool FittingCylinder::fitCylinderLeastSquare(const std::vector<cv::Point3d>& points, InsCylinder3D& result) {
//	// 存储点的数量
//	size_t num_points = points.size();
//	if (num_points < 3) {
//		result = InsCylinder3D();
//		return false;
//	}
//
//	// 计算点的中心
//	cv::Point3d centroid(0, 0, 0);
//	for (const auto& point : points) {
//		centroid += point;
//	}
//	centroid.x /= num_points;
//	centroid.y /= num_points;
//	centroid.z /= num_points;
//
//	// 计算协方差矩阵
//	cv::Mat cov = cv::Mat::zeros(3, 3, CV_64F);
//	for (const auto& point : points) {
//		cv::Mat diff = (cv::Mat_<double>(3, 1) << point.x - centroid.x, point.y - centroid.y, point.z - centroid.z);
//		cov += diff * diff.t();
//	}
//
//	// 计算特征值和特征向量
//	cv::Mat eigenvalues, eigenvectors;
//	cv::eigen(cov, eigenvalues, eigenvectors);
//
//	// 获取最大特征值的索引
//	int max_index;
//	cv::minMaxIdx(eigenvalues, nullptr, nullptr, nullptr, &max_index);
//
//	// 获取主方向并归一化
//	cv::Point3d axis_direction = cv::Point3d(eigenvectors.at<double>(max_index, 0),
//		eigenvectors.at<double>(max_index, 1),
//		eigenvectors.at<double>(max_index, 2));
//	double length = cv::norm(axis_direction);
//	if (length > 1e-6) {
//		axis_direction /= length; // 确保主方向是单位向量
//	}
//
//	// 计算半径：所有点到圆柱轴的距离
//	double radius_sum = 0.0;
//	for (const auto& point : points) {
//		cv::Point3d vec_to_point = point - centroid; // 点到中心的向量
//		double projection_length = axis_direction.dot(vec_to_point); // 在主方向上的投影
//		cv::Point3d projection_point = centroid + projection_length * axis_direction; // 在主方向上的投影点
//
//		// 计算距离
//		double distance_to_axis = cv::norm(point - projection_point);
//		radius_sum += distance_to_axis;
//	}
//	double radius = radius_sum / num_points; // 半径为所有距离的平均值
//
//	// 计算高度
//	double min_height = std::numeric_limits<double>::max();
//	double max_height = std::numeric_limits<double>::lowest();
//	for (const auto& point : points) {
//		double projection = axis_direction.dot(point - centroid);
//		min_height = std::min(min_height, projection);
//		max_height = std::max(max_height, projection);
//	}
//	double height = max_height - min_height;
//
//	// 整理结果
//	result = InsCylinder3D(centroid, axis_direction, radius, height);
//	return true;
//}
//
//
//
//
//
//
//bool FittingCylinder::run() {
//	this->cylinderresult = InsCylinder3D();
//	int nSize = PointsInput.size();
//	//
//	if (nSize >= 3) {
//		if (this->m_nFittingType == 0) {
//			//PCLRansac
//		    //[1]vector<point3d>转pcl点集格式
//			pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);
//			for (auto& point:this->PointsInput) {
//				pcl::PointXYZ point;
//				point.x = point.x;
//				point.y = point.y;
//				point.z = point.z;
//				cloud->points.push_back(point);
//			}
//			//
//			bool flag = fitCylinderpcl(cloud, this->cylinderresult,this->m_nMaxPointNum, this->m_nMaxiterations, this->m_dDistanceThreshold);
//			if (!flag) {
//				return fiterror();
//			}
//		}
//		else if(this->m_nFittingType == 1) {
//			//最小二乘
//			//[2]
//			bool flag = fitCylinderLeastSquare(this->PointsInput, this->cylinderresult);
//			if (!flag) {
//				return fiterror();
//			}
//		}
//	}
//	else {
//		return fiterror();
//	}
//	//【3】开始计算拟合误差
//	Distances.clear();
//	RMS = 0;
//	for (int i = 0; i < PointsInput.size(); i++) {
//		Distances.push_back(insmathobject.DistancePointCylinder3D( this->cylinderresult,this->PointsInput[i]));
//	}
//	double RMSPOW = 0;
//	double RMSNum = 0;
//	for (int i = 0; i < Distances.size(); i++) {
//		if (Distances[i] > -0.5) {
//			RMSNum++;
//			RMSPOW += Distances[i] * Distances[i];
//		}
//	}
//	RMS = sqrt(RMSPOW / RMSNum);
//	return true;
//}
//
//
//
//
