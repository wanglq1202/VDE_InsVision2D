#include "pch.h"
#include "InsBlobConnection.h"




bool InsBlobConnection::GetConnections_FromGreyImage(const cv::Mat& ImageInput, vector<Region_Points>& connections, uchar threshLow, uchar threshHigh) {


	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs;
	runs.reserve(ImageInput.rows);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//
	int ImageInputRows = ImageInput.rows;
	int ImageInputCols = ImageInput.cols;
	int ImageInputRows_1 = ImageInput.rows - 1;
	int ImageInputCols_1 = ImageInput.cols - 1;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	//
	//【处理第一行图像】
	uchar graynow;
	bool flag = 0;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	bool graynowflag;
	int lastrow_indexruns_size;
	const uchar *r_data = nullptr;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;
	for (r = 0; r < ImageInputRows; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		flag = 0;
		r_data = ImageInput.ptr<uchar>(r);
		//
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引


		//【处理除了最后一列外的所有列】
		for (c = 0; c < ImageInputCols; c++) {
			graynow = r_data[c];
			graynowflag = (graynow >= threshLow && graynow <= threshHigh);
			if (flag == 0) {
				if (graynowflag == 0) {
					//[1]
					continue;
				}
				else {
					//[2]
					runstarttemp = c;
					flag = 1;
					//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
					if (c == ImageInputCols_1) {
						//【计算当前run的label】
						runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
						runendtemp_1 = c + 1;   //runendtemp+1
						//如果不是第一行，判断和上一行哪些run相邻
						//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
						labelsintersection.clear();
						////【实现1】
						//for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
						//	elementrun = &lastrow_indexruns[i];
						//	if (elementrun->end < runstarttemp_1) {
						//		continue;
						//	}
						//	else if (runendtemp_1 < elementrun->start) {
						//		break;
						//	}
						//	else {
						//		labelsintersection.push_back(elementrun->label);
						//	}
						//}

						//【实现2】
						for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
							//elementrun = &lastrow_indexruns[i];
							if (lastrow_indexruns[i].end < runstarttemp_1) {
								continue;
							}
							else if (runendtemp_1 < lastrow_indexruns[i].start) {
								break;
							}
							else {
								labelsintersection.push_back(lastrow_indexruns[i].label);
							}
						}


						//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
						if (labelsintersection.size() > 1) {
							runlabeltemp = labelsintersection[0];
							//去重
							std::sort(labelsintersection.begin(), labelsintersection.end());
							it_temp = unique(labelsintersection.begin(), labelsintersection.end());
							labelsintersection.erase(it_temp, labelsintersection.end());
							//
							if (labelsintersection.size() > 1) {
								minindex_vector.push_back(labelsintersection[0]);  //countmninint
								label_equals.push_back(labelsintersection);
							}
						}
						else if (labelsintersection.size() == 1) {
							runlabeltemp = labelsintersection[0];
						}
						else {
							runlabeltemp = label;
							label++;
						}
						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
						flag = 0;
						continue;
					}
					continue;
				}
			}

			//[4]如果当前为0，结束一个run并保存
			if (graynowflag == 0) {                   //flag == 1 && 

				runstarttemp_1 = runstarttemp - 1;
				//runendtemp_1 = c;
				//如果不是第一行，判断和上一行哪些run相邻
				//1.遍历上一行的所有run，找出与当前run有重叠的所有run的编号
				labelsintersection.clear();
				////【实现1】
				valuetemp = 0;
				for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
					elementrun = &lastrow_indexruns[i];
					if (elementrun->end < runstarttemp_1) {
						continue;
					}
					else if (c < elementrun->start) {     //runendtemp_1
						break;
					}
					else {
						labelsintersection.push_back(elementrun->label);
						if (valuetemp == 0) {
							last_start_intersection = i;
							runlabeltemp = elementrun->label;
							valuetemp++;
						}
					}
				}

				//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
				if (valuetemp == 0) {
					runlabeltemp = label;
					label++;
				}
				else {
					/*runlabeltemp = labelsintersection[0];*/
					if (labelsintersection.size() > 1) {
						//去重
						std::sort(labelsintersection.begin(), labelsintersection.end());
						it_temp = unique(labelsintersection.begin(), labelsintersection.end());
						if (it_temp != labelsintersection.end()) {
							labelsintersection.erase(it_temp, labelsintersection.end());
							//
							if (labelsintersection.size() > 1) {
								minindex_vector.push_back(labelsintersection[0]);
								label_equals.push_back(labelsintersection);
							}
						}
						else {
							minindex_vector.push_back(labelsintersection[0]);
							label_equals.push_back(labelsintersection);
						}

					}
				}


				//3.
				thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
				flag = 0;
				continue;
			}

		}
		runs.push_back(thisrow_indexruns);
	}





	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
	int index_temp = 0;
	for (int&element : sort_minindex_vector) {
		for (int&element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}


	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));

	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	for (int i = 0; i < labelsbelongs.size(); i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}






	//【3.获取每个连通域包含的游程】
	connections.clear();
	connections.resize(count);
	Region_Points* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			//向element中添加点
			for (c = elementRun.start; c <= elementRun.end; c++) {
				element->points.emplace_back(c, elementRun.rownum);
			}
			element->area = element->points.size();
		}
	}

	return true;
}



bool InsBlobConnection::GetConnections_From01Image(const cv::Mat& ImageInput, vector<Region_Points>& connections) {


	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs;
	runs.reserve(ImageInput.rows);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//
	int ImageInputRows = ImageInput.rows;
	int ImageInputCols = ImageInput.cols;
	int ImageInputRows_1 = ImageInput.rows - 1;
	int ImageInputCols_1 = ImageInput.cols - 1;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	//
	//【处理第一行图像】
	bool flag = 0;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	uchar graynowflag;
	int lastrow_indexruns_size;
	const uchar *r_data = nullptr;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;
	for (r = 0; r < ImageInputRows; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		flag = 0;
		r_data = ImageInput.ptr<uchar>(r);
		//
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引


		//【处理除了最后一列外的所有列】
		for (c = 0; c < ImageInputCols; c++) {
			graynowflag = r_data[c];
			if (flag == 0) {
				if (graynowflag == 0) {
					//[1]
					continue;
				}
				else {
					//[2]
					runstarttemp = c;
					flag = 1;
					//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
					if (c == ImageInputCols_1) {
						//【计算当前run的label】
						runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
						runendtemp_1 = c + 1;   //runendtemp+1
						//如果不是第一行，判断和上一行哪些run相邻
						//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
						labelsintersection.clear();
						////【实现1】
						for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
							//elementrun = &lastrow_indexruns[i];
							if (lastrow_indexruns[i].end < runstarttemp_1) {
								continue;
							}
							else if (runendtemp_1 < lastrow_indexruns[i].start) {
								break;
							}
							else {
								labelsintersection.push_back(lastrow_indexruns[i].label);
							}
						}


						//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
						if (labelsintersection.size() > 1) {
							runlabeltemp = labelsintersection[0];
							//去重
							std::sort(labelsintersection.begin(), labelsintersection.end());
							it_temp = unique(labelsintersection.begin(), labelsintersection.end());
							labelsintersection.erase(it_temp, labelsintersection.end());
							//
							if (labelsintersection.size() > 1) {
								minindex_vector.push_back(labelsintersection[0]);  //countmninint
								label_equals.push_back(labelsintersection);
							}
						}
						else if (labelsintersection.size() == 1) {
							runlabeltemp = labelsintersection[0];
						}
						else {
							runlabeltemp = label;
							label++;
						}
						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
						flag = 0;
						continue;
					}
					continue;
				}
			}

			//[4]如果当前为0，结束一个run并保存
			if (graynowflag == 0) {                   //flag == 1 && 

				runstarttemp_1 = runstarttemp - 1;
				//runendtemp_1 = c;
				//如果不是第一行，判断和上一行哪些run相邻
				//1.遍历上一行的所有run，找出与当前run有重叠的所有run的编号
				labelsintersection.clear();
				////【实现1】
				valuetemp = 0;
				for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
					elementrun = &lastrow_indexruns[i];
					if (elementrun->end < runstarttemp_1) {
						continue;
					}
					else if (c < elementrun->start) {     //runendtemp_1
						break;
					}
					else {
						labelsintersection.push_back(elementrun->label);
						if (valuetemp == 0) {
							last_start_intersection = i;
							runlabeltemp = elementrun->label;
							valuetemp++;
						}
					}
				}

				//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
				if (valuetemp == 0) {
					runlabeltemp = label;
					label++;
				}
				else {
					/*runlabeltemp = labelsintersection[0];*/
					if (labelsintersection.size() > 1) {
						//去重
						std::sort(labelsintersection.begin(), labelsintersection.end());
						it_temp = unique(labelsintersection.begin(), labelsintersection.end());
						if (it_temp != labelsintersection.end()) {
							labelsintersection.erase(it_temp, labelsintersection.end());
							//
							if (labelsintersection.size() > 1) {
								minindex_vector.push_back(labelsintersection[0]);
								label_equals.push_back(labelsintersection);
							}
						}
						else {
							minindex_vector.push_back(labelsintersection[0]);
							label_equals.push_back(labelsintersection);
						}

					}
				}


				//3.
				thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
				flag = 0;
				continue;
			}

		}
		runs.push_back(thisrow_indexruns);
	}




	//insInfo("timeINS_1：获取游程信息, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
	int index_temp = 0;
	for (int&element : sort_minindex_vector) {
		for (int&element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}


	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));

	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	for (int i = 0; i < labelsbelongs.size(); i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}



	//insInfo("timeINS_2_2:梳理等价对, %.3f ms", insTime2(&tm0));





	//【3.获取每个连通域包含的游程】
	connections.clear();
	connections.resize(count);
	Region_Points* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			//向element中添加点
			for (c = elementRun.start; c <= elementRun.end; c++) {
				element->points.emplace_back(c, elementRun.rownum);
			}
			element->area = element->points.size();
		}
	}



	return true;
}





//[6]辅助函数：绘制结果
void InsBlobConnection::DrawConnection(cv::Mat& ImageDisp, vector<Region_Points>& connections) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int i = 0; i < connections.size(); i++) {
		for (int j = 0; j < connections[i].points.size(); j++) {
			ImageDisp.at <uchar>(connections[i].points[j]) = max(i % 255, 1);
		}
	}
	return;
}






////////////////////计算中心
bool InsBlobConnection::countcenters( vector<Region_Points>& connections, vector<cv::Point2d>& Centers) {
	///////////////////////////////////////////////【2】不考虑当前轮廓的blob属性
	Centers.clear();
	//计算各个轮廓的质心
	for (const Region_Points& element : connections) {
		double m00, m10, m01;
		moments3(element.points, m00, m10, m01);
		if (m00 > 0.0001) {
			Centers.emplace_back((m10 / m00), (m01 / m00));
		}
		else {
			return false;
		}
		continue;
	}

	return true;
}




////////////////////计算正交外接矩形

bool InsBlobConnection::countimageboundingboxes( vector<Region_Points>& connections, vector<cv::Rect>& Rectangle1s) {
	Rectangle1s.clear();
	int xmin, xmax, ymin, ymax;
	for (int i = 0; i < connections.size(); i++) {
		Rectangle1s.push_back(countimageboundingbox(connections[i].points));
	}
	return  true;
}







////////////////////计算最小外接圆
bool InsBlobConnection::countoutercircles( vector<Region_Points>& connections, vector<InsCircle>& Outercircles) {

	Outercircles.clear();
	cv::Point2f center;
	float radius;
	//
	for (const Region_Points& element : connections) {
		minEnclosingCircle(element.points, center, radius);
		Outercircles.push_back(InsCircle(center, radius));
	}
	return  true;
}



////////////////////计算最大内接圆

bool InsBlobConnection::countinnercircles( vector<Region_Points>& connections, vector<InsCircle>& Innercircles) {

	Innercircles.clear();
	//
	for ( Region_Points& element : connections) {
		Innercircles.push_back(countmaxcircle(element.points));
	}
	return  true;
}


