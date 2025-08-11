#include"pch.h"
#include"InsMath.h"




double InsMath::DistancePointPlane3D(InsPlane3D& plane, cv::Point3d& point) {
	// 计算分子部分: Ax + By + Cz + D
	double numerator = std::abs(plane.normal.x * point.x + plane.normal.y * point.y + plane.normal.z * point.z + plane.D);
	// 计算法向量的模
	double denominator = std::sqrt(plane.normal.x * plane.normal.x + plane.normal.y * plane.normal.y + plane.normal.z * plane.normal.z);
	//
	return numerator / denominator;
}






cv::Point3d InsMath::FindFootPointPlane3D(InsPlane3D& plane, cv::Point3d& point) {
	// 计算点到平面的距离
	double dist = (plane.normal.x * point.x + plane.normal.y * point.y + plane.normal.z * point.z + plane.D) /
		(plane.normal.x * plane.normal.x + plane.normal.y * plane.normal.y + plane.normal.z * plane.normal.z);

	// 计算垂足位置
	cv::Point3d foot;
	foot.x = point.x - dist * plane.normal.x;
	foot.y = point.y - dist * plane.normal.y;
	foot.z = point.z - dist * plane.normal.z;

	return foot;
}




double InsMath::DistancePointCylinder3D( InsCylinder3D& cylinder,  cv::Point3d& point) {
	// 计算点到圆柱轴线的向量
	cv::Point3d vec_to_axis = point - cylinder.axispoint;

	// 计算点到轴线的投影
	double t = vec_to_axis.dot(cylinder.axisdirection) / cv::norm(cylinder.axisdirection);

	// 计算投影点
	cv::Point3d projected_point = cylinder.axispoint + t * cylinder.axisdirection;

	// 计算点到轴线的垂直距离
	double dist_to_axis = cv::norm(point - projected_point);

	// 判断投影点是否在圆柱的高度范围内
	if (t < 0) {  // 圆柱下端
		cv::Point3d bottom_point = cylinder.axispoint;
		return cv::norm(point - bottom_point);
	}
	else if (t > cylinder.height) {  // 圆柱上端
		cv::Point3d top_point = cylinder.axispoint + cylinder.axisdirection * cylinder.height;
		return cv::norm(point - top_point);
	}
	else {  // 在圆柱的高度范围内
		return std::abs(dist_to_axis - cylinder.radius);
	}
}





double InsMath::DistancePointSphere3D( InsSphere3D& sphere,  cv::Point3d& point) {
	// 计算点到球心的距离
	double dist_to_center = cv::norm(point - sphere.center);
	// 点到球面的距离
	return dist_to_center - sphere.radius;
}





double InsMath::DistancePointLine3D( InsLine3D& line,  cv::Point3d& point) {
	// 计算点到直线起点的向量
	cv::Point3d vec_to_line_start = point - line.start;

	// 计算方向向量的长度
	double direction_length = cv::norm(line.direction);

	// 计算点到直线的投影比例 t
	double t = vec_to_line_start.dot(line.direction) / (direction_length * direction_length);

	// 计算投影点
	cv::Point3d projection_point = line.start + t * line.direction;

	// 计算点到投影点的距离
	return cv::norm(point - projection_point);
}





double InsMath::DistancePointLineSegment3D(InsLineSegment3D& linesegment, cv::Point3d& point){
	// 获取方向向量
	cv::Point3d dir = linesegment.direction();
	// 计算点到线段起点的向量
	cv::Point3d v = point - linesegment.start;
	// 计算投影比例 t
	double t = v.dot(dir);  // 点在方向向量上的投影
	// 限制 t 在 [0, length] 范围内
	t = std::max(0.0, std::min(linesegment.length(), t));
	// 计算最近点
	cv::Point3d closestPoint = linesegment.start + t * dir;
	// 返回点到最近点的距离
	return cv::norm(point - closestPoint);
}






double InsMath::AnglePlanePlane3D(InsPlane3D& plane1, InsPlane3D& plane2) {
	// 提取法向量
	cv::Point3d n1 = plane1.normal;
	cv::Point3d n2 = plane2.normal;
	// 计算法向量的点积
	double dotProduct = n1.dot(n2);
	// 计算法向量的模
	double magnitude1 = cv::norm(n1);
	double magnitude2 = cv::norm(n2);
	// 计算夹角的余弦值
	double cosTheta = dotProduct / (magnitude1 * magnitude2);
	// 确保 cosTheta 在 [-1, 1] 之间，避免数值不稳定
	cosTheta = std::max(-1.0, std::min(1.0, cosTheta));
	// 计算夹角并转换为弧度
	double angle = std::acos(cosTheta);
	// 返回夹角（单位：弧度）
	return angle;
}




double InsMath::DistancePointPoint3D(cv::Point3d& p1, cv::Point3d& p2) {
	return cv::norm(p1 - p2);
}




double  InsMath::DistancePointCircle3D(InsCircle3D& circle,cv::Point3d& point) {
	double distToCenter = DistancePointPoint3D(circle.center, point);
	return distToCenter - circle.radius;
}


