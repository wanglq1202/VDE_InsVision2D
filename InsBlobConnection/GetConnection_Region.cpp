#include "pch.h"
#include "InsBlobConnection.h"



bool InsBlobConnection::GetConnections_FromGreyImage(cv::Mat& ImageInput, vector<Region>& connections, uchar threshLow, uchar threshHigh) {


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
				if (graynowflag==0) {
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
			else {
				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
				if (c == ImageInputCols_1) {
					//【计算当前run的label】
					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
					runendtemp_1 = c + 1;   //runendtemp+1
					//如果不是第一行，判断和上一行哪些run相邻
					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
					labelsintersection.clear();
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
				//【实现2】
				//valuetemp = 0;
				//for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				//	//elementrun = &lastrow_indexruns[i];
				//	if (lastrow_indexruns[i].end < runstarttemp_1) {
				//		continue;
				//	}
				//	else if (runendtemp_1 < lastrow_indexruns[i].start) {
				//		break;
				//	}
				//	else {
				//		labelsintersection.push_back(lastrow_indexruns[i].label);
				//		if (valuetemp == 0) {
				//			last_start_intersection = i;
				//			runlabeltemp = lastrow_indexruns[i].label;
				//			valuetemp++;
				//		}
				//	}
				//}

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
	Region* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			if (r > element->rowend) {
				element->rowend = r;
				element->col_informations.insert(element->col_informations.end(), { elementRun.start ,elementRun.end });
				if (element->rowstart == -1) {
					element->rowstart = r;
				}
				element->area += (elementRun.end - elementRun.start + 1);
			}
			else {
				element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start,elementRun.end });

				//element->col_informations.back().push_back(elementRun.start);
				//element->col_informations.back().push_back(elementRun.end);
				element->area += (elementRun.end - elementRun.start + 1);
			}
		}
		r++;
	}





	//insInfo("timeINS_3:打包连通域, %.3f ms", insTime2(&tm0));
	//insInfo("timeINS:阈值分割+提取连通域+计算面积总耗时, %.3f ms", insTime2(&tm1));
	return true;
}


bool InsBlobConnection::GetConnections_FromGreyImage(cv::Mat& ImageInput, vector<Region>& connections, uchar threshLow, uchar threshHigh, int offsetx, int offsety, int MaxResultNums) {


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
			else {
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
					//【实现2】
					//valuetemp = 0;
					//for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
					//	//elementrun = &lastrow_indexruns[i];
					//	if (lastrow_indexruns[i].end < runstarttemp_1) {
					//		continue;
					//	}
					//	else if (runendtemp_1 < lastrow_indexruns[i].start) {
					//		break;
					//	}
					//	else {
					//		labelsintersection.push_back(lastrow_indexruns[i].label);
					//		if (valuetemp == 0) {
					//			last_start_intersection = i;
					//			runlabeltemp = lastrow_indexruns[i].label;
					//			valuetemp++;
					//		}
					//	}
					//}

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

				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
				if (c == ImageInputCols_1) {
					//【计算当前run的label】
					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
					runendtemp_1 = c + 1;   //runendtemp+1
					//如果不是第一行，判断和上一行哪些run相邻
					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
					labelsintersection.clear();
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
	if (count<=this->MaxResultsNum || this->MaxResultsNum<1) {
		connections.clear();
		connections.resize(count);
		Region* element = nullptr;
		r = 0;
		for (const vector<Run>& elementRuns : runs) {
			for (const Run& elementRun : elementRuns) {
				element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
				if (r + offsety > element->rowend) {
					element->rowend = r + offsety;
					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
					if (element->rowstart == -1) {
						element->rowstart = r + offsety;
					}
					element->area += (elementRun.end - elementRun.start + 1);
				}
				else {
					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });

					//element->col_informations.back().push_back(elementRun.start);
					//element->col_informations.back().push_back(elementRun.end);
					element->area += (elementRun.end - elementRun.start + 1);
				}
			}
			r++;
		}
	}
	else {
		connections.clear();
		connections.resize(this->MaxResultsNum);
		Region* element = nullptr;
		r = 0;
		for (const vector<Run>& elementRuns : runs) {
			for (const Run& elementRun : elementRuns) {
				int index_t = map_LabelsInResults[labeltoconnection[elementRun.label]];
				if (index_t>= this->MaxResultsNum) {
					continue;
				}
				element = &connections[index_t];
				if (r + offsety > element->rowend) {
					element->rowend = r + offsety;
					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
					if (element->rowstart == -1) {
						element->rowstart = r + offsety;
					}
					element->area += (elementRun.end - elementRun.start + 1);
				}
				else {
					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });

					//element->col_informations.back().push_back(elementRun.start);
					//element->col_informations.back().push_back(elementRun.end);
					element->area += (elementRun.end - elementRun.start + 1);
				}
			}
			r++;
		}
	}



	return true;
}



bool InsBlobConnection::GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections) {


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
			graynowflag = (graynow!=0);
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
			else {
				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
				if (c == ImageInputCols_1) {
					//【计算当前run的label】
					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
					runendtemp_1 = c + 1;   //runendtemp+1
					//如果不是第一行，判断和上一行哪些run相邻
					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
					labelsintersection.clear();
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
				//【实现2】
				//valuetemp = 0;
				//for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				//	//elementrun = &lastrow_indexruns[i];
				//	if (lastrow_indexruns[i].end < runstarttemp_1) {
				//		continue;
				//	}
				//	else if (runendtemp_1 < lastrow_indexruns[i].start) {
				//		break;
				//	}
				//	else {
				//		labelsintersection.push_back(lastrow_indexruns[i].label);
				//		if (valuetemp == 0) {
				//			last_start_intersection = i;
				//			runlabeltemp = lastrow_indexruns[i].label;
				//			valuetemp++;
				//		}
				//	}
				//}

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
	Region* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			if (r > element->rowend) {
				element->rowend = r;
				element->col_informations.insert(element->col_informations.end(), { elementRun.start ,elementRun.end });
				if (element->rowstart == -1) {
					element->rowstart = r;
				}
				element->area += (elementRun.end - elementRun.start + 1);
			}
			else {
				element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start,elementRun.end });

				//element->col_informations.back().push_back(elementRun.start);
				//element->col_informations.back().push_back(elementRun.end);
				element->area += (elementRun.end - elementRun.start + 1);
			}
		}
		r++;
	}





	//insInfo("timeINS_3:打包连通域, %.3f ms", insTime2(&tm0));
	//insInfo("timeINS:阈值分割+提取连通域+计算面积总耗时, %.3f ms", insTime2(&tm1));
	return true;
}










//加速过程中版本

bool InsBlobConnection::GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums) {

	//auto tm0 = insTime(0);


	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(ImageInput.rows);                          //图像上所有游程的集合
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
	const uchar* r_data = nullptr;
	const Run* elementrun = nullptr;
	//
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
			graynowflag = (graynow != 0);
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
							std::sort(labelsintersection.begin(), labelsintersection.end());
							labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
							if (labelsintersection.size() > 1) {
								label_equals.push_back(labelsintersection);
							}
						}

						//
						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
						flag = 0;
						continue;
					}
					continue;
				}
			}
			else {
				//[4]如果当前为0，结束一个run并保存
				if (graynowflag == 0) {                   //flag == 1 && 

					runstarttemp_1 = runstarttemp - 1;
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
						std::sort(labelsintersection.begin(), labelsintersection.end());
						labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
						if (labelsintersection.size() > 1) {
							label_equals.push_back(labelsintersection);
						}
					}


					//3.
					thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
					flag = 0;
					continue;
				}



				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
				if (c == ImageInputCols_1) {
					//【计算当前run的label】
					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
					runendtemp_1 = c + 1;   //runendtemp+1
					//如果不是第一行，判断和上一行哪些run相邻
					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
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
						std::sort(labelsintersection.begin(), labelsintersection.end());
						labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
						if (labelsintersection.size() > 1) {
							label_equals.push_back(labelsintersection);
						}
					}

					///
					thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
					flag = 0;
					continue;
				}
			}
		}
		runs[r] = (thisrow_indexruns);
	}

	//insInfo("timeINS_1:获取游程, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as_sortyet(label_equals);
	//
	int index_temp = 0;
	for (int& element : sort_minindex_vector) {
		for (int& element1 : label_equals[element]) {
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
	int labelsbelongssize = labelsbelongs.size();
	for (int i = 0; i < labelsbelongssize; i++) {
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


	//insInfo("timeINS_2:梳理等价对, %.3f ms", insTime2(&tm0));



	//【3.获取每个连通域包含的游程】
	if (count <= this->MaxResultsNum || this->MaxResultsNum < 1) {
		connections.clear();
		connections.resize(count);
		Region* element = nullptr;
		r = 0;
		for (const vector<Run>& elementRuns : runs) {
			for (const Run& elementRun : elementRuns) {
				element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
				if (r + offsety > element->rowend) {
					element->rowend = r + offsety;
					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
					if (element->rowstart == -1) {
						element->rowstart = r + offsety;
					}
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.push_back({ elementRun });
				}
				else {
					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });

					//element->col_informations.back().push_back(elementRun.start);
					//element->col_informations.back().push_back(elementRun.end);
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.back().push_back(elementRun);
				}
			}
			r++;
		}
	}
	else {
		connections.clear();
		connections.resize(this->MaxResultsNum);
		Region* element = nullptr;
		r = 0;
		for (const vector<Run>& elementRuns : runs) {
			for (const Run& elementRun : elementRuns) {
				int index_t = map_LabelsInResults[labeltoconnection[elementRun.label]];
				if (index_t >= this->MaxResultsNum) {
					continue;
				}
				element = &connections[index_t];
				if (r + offsety > element->rowend) {
					element->rowend = r + offsety;
					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
					if (element->rowstart == -1) {
						element->rowstart = r + offsety;
					}
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.push_back({ elementRun });
				}
				else {
					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });
					//element->col_informations.back().push_back(elementRun.start);
					//element->col_informations.back().push_back(elementRun.end);
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.back().push_back(elementRun );
				}
			}
			r++;
		}
	}


	//insInfo("timeINS_3:数据打包, %.3f ms", insTime2(&tm0));

	return true;
}







//稳定版本0402

//bool InsBlobConnection::GetConnections_FromBinaryImage(Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums) {
//
//	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
//	vector<vector<Run>> runs(ImageInput.rows);                          //图像上所有游程的集合
//	vector<vector<int>> label_equals;           //label等价对
//	//
//	int label = 0;
//	//
//	int runstarttemp = 0;
//	int runlabeltemp = 0;
//	//
//	int r, c;
//	//
//	int ImageInputRows = ImageInput.rows;
//	int ImageInputCols = ImageInput.cols;
//	int ImageInputRows_1 = ImageInput.rows - 1;
//	int ImageInputCols_1 = ImageInput.cols - 1;
//	//中间变量
//	vector<int> labelsintersection;
//	int runstarttemp_1 = 0;   //runstarttemp-1
//	int runendtemp_1 = 0;   //runendtemp+1
//	vector<Run> thisrow_indexruns;
//	vector<Run> lastrow_indexruns;
//	//
//	vector<int>::iterator it_temp;
//	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
//	int i;
//	//
//	//【处理第一行图像】
//	uchar graynow;
//	bool flag = 0;
//	int valuetemp;
//	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
//	bool graynowflag;
//	int lastrow_indexruns_size;
//	const uchar *r_data = nullptr;
//	const Run* elementrun = nullptr;
//	//
//	for (r = 0; r < ImageInputRows; r++) {
//		lastrow_indexruns = thisrow_indexruns;
//		lastrow_indexruns_size = lastrow_indexruns.size();
//		//
//		thisrow_indexruns.clear();   //本行内的run
//		flag = 0;
//		r_data = ImageInput.ptr<uchar>(r);
//		//
//		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
//
//
//		//【处理除了最后一列外的所有列】
//		for (c = 0; c < ImageInputCols; c++) {
//			graynow = r_data[c];
//			graynowflag = (graynow != 0);
//			if (flag == 0) {
//				if (graynowflag == 0) {
//					//[1]
//					continue;
//				}
//				else {
//					//[2]
//					runstarttemp = c;
//					flag = 1;
//					//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//					if (c == ImageInputCols_1) {
//						//【计算当前run的label】
//						runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
//						runendtemp_1 = c + 1;   //runendtemp+1
//						//如果不是第一行，判断和上一行哪些run相邻
//						//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//						labelsintersection.clear();
//						//【实现2】
//						for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//							elementrun = &lastrow_indexruns[i];
//							if (elementrun->end < runstarttemp_1) {
//								continue;
//							}
//							else if (runendtemp_1 < elementrun->start) {
//								break;
//							}
//							else {
//								labelsintersection.push_back(elementrun->label);
//							}
//						}
//
//						//std::sort(labelsintersection.begin(), labelsintersection.end());
//						//labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
//
//						//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//						if (labelsintersection.size() > 1) {
//							runlabeltemp = labelsintersection[0];
//							//
//							label_equals.push_back(labelsintersection);
//						}
//						else if (labelsintersection.size() == 1) {
//							runlabeltemp = labelsintersection[0];
//						}
//						else {
//							runlabeltemp = label;
//							label++;
//						}
//						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
//						flag = 0;
//						continue;
//					}
//					continue;
//				}
//			}
//			else {
//				//[4]如果当前为0，结束一个run并保存
//				if (graynowflag == 0) {                   //flag == 1 && 
//
//					runstarttemp_1 = runstarttemp - 1;
//					//如果不是第一行，判断和上一行哪些run相邻
//					//1.遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//					labelsintersection.clear();
//					////【实现1】
//					valuetemp = 0;
//					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//						elementrun = &lastrow_indexruns[i];
//						if (elementrun->end < runstarttemp_1) {
//							continue;
//						}
//						else if (c < elementrun->start) {     //runendtemp_1
//							break;
//						}
//						else {
//							labelsintersection.push_back(elementrun->label);
//							if (valuetemp == 0) {
//								last_start_intersection = i;
//								runlabeltemp = elementrun->label;
//								valuetemp++;
//							}
//						}
//					}
//
//					//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//					if (valuetemp == 0) {
//						runlabeltemp = label;
//						label++;
//					}
//					else {
//						if (labelsintersection.size() > 1) {
//							label_equals.push_back(labelsintersection);
//						}
//					}
//
//
//					//3.
//					thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
//					flag = 0;
//					continue;
//				}
//
//
//
//				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//				if (c == ImageInputCols_1) {
//					//【计算当前run的label】
//					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
//					runendtemp_1 = c + 1;   //runendtemp+1
//					//如果不是第一行，判断和上一行哪些run相邻
//					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//					labelsintersection.clear();
//					//【实现2】
//					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//						//elementrun = &lastrow_indexruns[i];
//						if (lastrow_indexruns[i].end < runstarttemp_1) {
//							continue;
//						}
//						else if (runendtemp_1 < lastrow_indexruns[i].start) {
//							break;
//						}
//						else {
//							labelsintersection.push_back(lastrow_indexruns[i].label);
//						}
//					}
//
//
//					//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//					if (labelsintersection.size() > 1) {
//						runlabeltemp = labelsintersection[0];
//						label_equals.push_back(labelsintersection);
//					}
//					else if (labelsintersection.size() == 1) {
//						runlabeltemp = labelsintersection[0];
//					}
//					else {
//						runlabeltemp = label;
//						label++;
//					}
//					thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
//					flag = 0;
//					continue;
//				}
//			}
//		}
//		runs[r]=(thisrow_indexruns);
//	}
//
//
//
//
//
//	//【2.梳理等价对】
//	//【1】
//	//[1]数据初始化
//	vector<vector<int>> labelsbelongs(label);
//	vector<int> labeltoconnection(label);
//	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);
//
//	//[2]
//	//将等价对按照最小label从小到大排序（存入label_equals_sort）
//	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
//	vector<int> sort_minindex_vector = sort_indexes_as(label_equals);
//	int index_temp = 0;
//	for (int&element : sort_minindex_vector) {
//		for (int&element1 : label_equals[element]) {
//			labelsbelongs[element1].push_back(index_temp);
//		}
//		index_temp++;
//	}
//
//
//	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));
//
//	//【2】
//	//labeltoconnection为本步要输出的label的查找表
//	vector<int> map_LabelsInResults(label, -1);
//	int count = 0;
//	vector<int> Add_labelsbelongs;
//	vector<int> Do_labelsbelongs;
//	//
//	int labelsbelongssize = labelsbelongs.size();
//	for (int i = 0; i < labelsbelongssize; i++) {
//		if (labeltoconnection[i] != i) {
//			continue;
//		}
//		map_LabelsInResults[i] = count;
//		count++;
//		//
//		Do_labelsbelongs = { i };
//		while (1) {
//			Add_labelsbelongs.clear();
//			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
//				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
//					for (int& p : label_equals[sort_minindex_vector[k]]) {
//						if (labeltoconnection[p] != i) {
//							labeltoconnection[p] = i;
//							Add_labelsbelongs.push_back(p);
//						}
//
//					}
//				}
//			}
//			if (Add_labelsbelongs.size() == 0) {
//				break;
//			}
//			else {
//				Do_labelsbelongs = Add_labelsbelongs;
//			}
//		}
//	}
//
//
//
//	//【3.获取每个连通域包含的游程】
//	if (count <= this->MaxResultsNum || this->MaxResultsNum < 1) {
//		connections.clear();
//		connections.resize(count);
//		Region* element = nullptr;
//		r = 0;
//		for (const vector<Run>& elementRuns : runs) {
//			for (const Run& elementRun : elementRuns) {
//				element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
//				if (r + offsety > element->rowend) {
//					element->rowend = r + offsety;
//					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
//					if (element->rowstart == -1) {
//						element->rowstart = r + offsety;
//					}
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//				else {
//					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });
//
//					//element->col_informations.back().push_back(elementRun.start);
//					//element->col_informations.back().push_back(elementRun.end);
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//			}
//			r++;
//		}
//	}
//	else {
//		connections.clear();
//		connections.resize(this->MaxResultsNum);
//		Region* element = nullptr;
//		r = 0;
//		for (const vector<Run>& elementRuns : runs) {
//			for (const Run& elementRun : elementRuns) {
//				int index_t = map_LabelsInResults[labeltoconnection[elementRun.label]];
//				if (index_t >= this->MaxResultsNum) {
//					continue;
//				}
//				element = &connections[index_t];
//				if (r + offsety > element->rowend) {
//					element->rowend = r + offsety;
//					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
//					if (element->rowstart == -1) {
//						element->rowstart = r + offsety;
//					}
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//				else {
//					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });
//
//					//element->col_informations.back().push_back(elementRun.start);
//					//element->col_informations.back().push_back(elementRun.end);
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//			}
//			r++;
//		}
//	}
//	return true;
//}





//稳定版本

//bool InsBlobConnection::GetConnections_FromBinaryImage(Mat& ImageInput, vector<Region>& connections,int offsetx,int offsety,int MaxResultNums) {
//
//	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
//	vector<vector<Run>> runs;
//	runs.reserve(ImageInput.rows);                          //图像上所有游程的集合
//	vector<vector<int>> label_equals;           //label等价对
//	//
//	int label = 0;
//	//
//	int runstarttemp = 0;
//	int runlabeltemp = 0;
//	//
//	int r, c;
//	//
//	int ImageInputRows = ImageInput.rows;
//	int ImageInputCols = ImageInput.cols;
//	int ImageInputRows_1 = ImageInput.rows - 1;
//	int ImageInputCols_1 = ImageInput.cols - 1;
//	//中间变量
//	vector<int> labelsintersection;
//	int runstarttemp_1 = 0;   //runstarttemp-1
//	int runendtemp_1 = 0;   //runendtemp+1
//	vector<Run> thisrow_indexruns;
//	vector<Run> lastrow_indexruns;
//	//
//	vector<int>::iterator it_temp;
//	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
//	int i;
//	//
//	//【处理第一行图像】
//	uchar graynow;
//	bool flag = 0;
//	int valuetemp;
//	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
//	bool graynowflag;
//	int lastrow_indexruns_size;
//	const uchar *r_data = nullptr;
//	const Run* elementrun = nullptr;
//	//
//	vector<int> minindex_vector;
//	for (r = 0; r < ImageInputRows; r++) {
//		lastrow_indexruns = thisrow_indexruns;
//		lastrow_indexruns_size = lastrow_indexruns.size();
//		//
//		thisrow_indexruns.clear();   //本行内的run
//		flag = 0;
//		r_data = ImageInput.ptr<uchar>(r);
//		//
//		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
//
//
//		//【处理除了最后一列外的所有列】
//		for (c = 0; c < ImageInputCols; c++) {
//			graynow = r_data[c];
//			graynowflag = (graynow != 0);
//			if (flag == 0) {
//				if (graynowflag == 0) {
//					//[1]
//					continue;
//				}
//				else {
//					//[2]
//					runstarttemp = c;
//					flag = 1;
//					//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//					if (c == ImageInputCols_1) {
//						//【计算当前run的label】
//						runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
//						runendtemp_1 = c + 1;   //runendtemp+1
//						//如果不是第一行，判断和上一行哪些run相邻
//						//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//						labelsintersection.clear();
//						//【实现2】
//						for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//							//elementrun = &lastrow_indexruns[i];
//							if (lastrow_indexruns[i].end < runstarttemp_1) {
//								continue;
//							}
//							else if (runendtemp_1 < lastrow_indexruns[i].start) {
//								break;
//							}
//							else {
//								labelsintersection.push_back(lastrow_indexruns[i].label);
//							}
//						}
//
//
//						//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//						if (labelsintersection.size() > 1) {
//							runlabeltemp = labelsintersection[0];
//							//去重
//							std::sort(labelsintersection.begin(), labelsintersection.end());
//							it_temp = unique(labelsintersection.begin(), labelsintersection.end());
//							labelsintersection.erase(it_temp, labelsintersection.end());
//							//
//							if (labelsintersection.size() > 1) {
//								minindex_vector.push_back(labelsintersection[0]);  //countmninint
//								label_equals.push_back(labelsintersection);
//							}
//						}
//						else if (labelsintersection.size() == 1) {
//							runlabeltemp = labelsintersection[0];
//						}
//						else {
//							runlabeltemp = label;
//							label++;
//						}
//						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
//						flag = 0;
//						continue;
//					}
//					continue;
//				}
//			}
//			else {
//				//[4]如果当前为0，结束一个run并保存
//				if (graynowflag == 0) {                   //flag == 1 && 
//
//					runstarttemp_1 = runstarttemp - 1;
//					//runendtemp_1 = c;
//					//如果不是第一行，判断和上一行哪些run相邻
//					//1.遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//					labelsintersection.clear();
//					////【实现1】
//					valuetemp = 0;
//					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//						elementrun = &lastrow_indexruns[i];
//						if (elementrun->end < runstarttemp_1) {
//							continue;
//						}
//						else if (c < elementrun->start) {     //runendtemp_1
//							break;
//						}
//						else {
//							labelsintersection.push_back(elementrun->label);
//							if (valuetemp == 0) {
//								last_start_intersection = i;
//								runlabeltemp = elementrun->label;
//								valuetemp++;
//							}
//						}
//					}
//
//					//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//					if (valuetemp == 0) {
//						runlabeltemp = label;
//						label++;
//					}
//					else {
//						/*runlabeltemp = labelsintersection[0];*/
//						if (labelsintersection.size() > 1) {
//							//去重
//							std::sort(labelsintersection.begin(), labelsintersection.end());
//							it_temp = unique(labelsintersection.begin(), labelsintersection.end());
//							if (it_temp != labelsintersection.end()) {
//								labelsintersection.erase(it_temp, labelsintersection.end());
//								//
//								if (labelsintersection.size() > 1) {
//									minindex_vector.push_back(labelsintersection[0]);
//									label_equals.push_back(labelsintersection);
//								}
//							}
//							else {
//								minindex_vector.push_back(labelsintersection[0]);
//								label_equals.push_back(labelsintersection);
//							}
//
//						}
//					}
//
//
//					//3.
//					thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
//					flag = 0;
//					continue;
//				}
//				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
//				if (c == ImageInputCols_1) {
//					//【计算当前run的label】
//					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
//					runendtemp_1 = c + 1;   //runendtemp+1
//					//如果不是第一行，判断和上一行哪些run相邻
//					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
//					labelsintersection.clear();
//					//【实现2】
//					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
//						//elementrun = &lastrow_indexruns[i];
//						if (lastrow_indexruns[i].end < runstarttemp_1) {
//							continue;
//						}
//						else if (runendtemp_1 < lastrow_indexruns[i].start) {
//							break;
//						}
//						else {
//							labelsintersection.push_back(lastrow_indexruns[i].label);
//						}
//					}
//
//
//					//[2]如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
//					if (labelsintersection.size() > 1) {
//						runlabeltemp = labelsintersection[0];
//						//去重
//						std::sort(labelsintersection.begin(), labelsintersection.end());
//						it_temp = unique(labelsintersection.begin(), labelsintersection.end());
//						labelsintersection.erase(it_temp, labelsintersection.end());
//						//
//						if (labelsintersection.size() > 1) {
//							minindex_vector.push_back(labelsintersection[0]);  //countmninint
//							label_equals.push_back(labelsintersection);
//						}
//					}
//					else if (labelsintersection.size() == 1) {
//						runlabeltemp = labelsintersection[0];
//					}
//					else {
//						runlabeltemp = label;
//						label++;
//					}
//					thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
//					flag = 0;
//					continue;
//				}
//			}
//
//
//		}
//		runs.push_back(thisrow_indexruns);
//	}
//
//
//
//
//	//insInfo("timeINS_1：获取游程信息, %.3f ms", insTime2(&tm0));
//
//
//
//
//	//【2.梳理等价对】
//	//【1】
//	//[1]数据初始化
//	vector<vector<int>> labelsbelongs(label);
//	vector<int> labeltoconnection(label);
//	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);
//
//	//[2]
//	//将等价对按照最小label从小到大排序（存入label_equals_sort）
//	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
//	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
//	int index_temp = 0;
//	for (int&element : sort_minindex_vector) {
//		for (int&element1 : label_equals[element]) {
//			labelsbelongs[element1].push_back(index_temp);
//		}
//		index_temp++;
//	}
//
//
//	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));
//
//	//【2】
//	//labeltoconnection为本步要输出的label的查找表
//	vector<int> map_LabelsInResults(label, -1);
//	int count = 0;
//	vector<int> Add_labelsbelongs;
//	vector<int> Do_labelsbelongs;
//	//
//	int labelsbelongssize = labelsbelongs.size();
//	for (int i = 0; i < labelsbelongssize; i++) {
//		if (labeltoconnection[i] != i) {
//			continue;
//		}
//		map_LabelsInResults[i] = count;
//		count++;
//		//
//		Do_labelsbelongs = { i };
//		while (1) {
//			Add_labelsbelongs.clear();
//			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
//				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
//					for (int& p : label_equals[sort_minindex_vector[k]]) {
//						if (labeltoconnection[p] != i) {
//							labeltoconnection[p] = i;
//							Add_labelsbelongs.push_back(p);
//						}
//
//					}
//				}
//			}
//			if (Add_labelsbelongs.size() == 0) {
//				break;
//			}
//			else {
//				Do_labelsbelongs = Add_labelsbelongs;
//			}
//		}
//	}
//
//
//
//	//insInfo("timeINS_2_2:梳理等价对, %.3f ms", insTime2(&tm0));
//
//
//
//
//    //【3.获取每个连通域包含的游程】
//	if (count <= this->MaxResultsNum || this->MaxResultsNum < 1) {
//		connections.clear();
//		connections.resize(count);
//		Region* element = nullptr;
//		r = 0;
//		for (const vector<Run>& elementRuns : runs) {
//			for (const Run& elementRun : elementRuns) {
//				element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
//				if (r + offsety > element->rowend) {
//					element->rowend = r + offsety;
//					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
//					if (element->rowstart == -1) {
//						element->rowstart = r + offsety;
//					}
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//				else {
//					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });
//
//					//element->col_informations.back().push_back(elementRun.start);
//					//element->col_informations.back().push_back(elementRun.end);
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//			}
//			r++;
//		}
//	}
//	else {
//		connections.clear();
//		connections.resize(this->MaxResultsNum);
//		Region* element = nullptr;
//		r = 0;
//		for (const vector<Run>& elementRuns : runs) {
//			for (const Run& elementRun : elementRuns) {
//				int index_t = map_LabelsInResults[labeltoconnection[elementRun.label]];
//				if (index_t >= this->MaxResultsNum) {
//					continue;
//				}
//				element = &connections[index_t];
//				if (r + offsety > element->rowend) {
//					element->rowend = r + offsety;
//					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
//					if (element->rowstart == -1) {
//						element->rowstart = r + offsety;
//					}
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//				else {
//					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });
//
//					//element->col_informations.back().push_back(elementRun.start);
//					//element->col_informations.back().push_back(elementRun.end);
//					element->area += (elementRun.end - elementRun.start + 1);
//				}
//			}
//			r++;
//		}
//	}
//	return true;
//}






bool InsBlobConnection::TransToRegion_Points(const vector<Region>& regions, vector<Region_Points>& region_points) {

	region_points.clear();
	region_points.resize(regions.size());
	const vector<int>* vi = nullptr;
	int i = -1;
	//
	for (const Region&element : regions) {
		i++;
		region_points[i].area = element.area;
		region_points[i].points.resize(element.area);
		int count = 0;
		for (int j = 0; j < element.col_informations.size();j++) {
			vi = &element.col_informations[j];
			for (int k = 0; k < vi->size();k+=2) {
				for (int p = (*vi)[k]; p<= (*vi)[k+1]; p++) {
					region_points[i].points[count].x = p;
					region_points[i].points[count].y = j + element.rowstart;
					count++;
				}
			}
		}
	}
	return true;
}




bool InsBlobConnection::TransToRegion_Points(const Region& region, Region_Points& region_point) {
	////[实现1]
	//const vector<int>* vi = nullptr;
	//region_point.area = region.area;
	//region_point.points.resize(region.area);
	//int count = 0;
	//for (int j = 0; j < region.col_informations.size(); j++) {
	//	vi = &region.col_informations[j];
	//	for (int k = 0; k < vi->size(); k += 2) {
	//		for (int p = (*vi)[k]; p <= (*vi)[k + 1]; p++) {
	//			region_point.points[count].x = p;
	//			region_point.points[count].y = j + region.rowstart;
	//			count++;
	//		}
	//	}
	//}

	//[实现2]
	const vector<int>* vi = nullptr;
	region_point.points.clear();
	for (int j = 0; j < region.col_informations.size(); j++) {
		vi = &region.col_informations[j];
		for (int k = 0; k < vi->size(); k += 2) {
			for (int p = (*vi)[k]; p <= (*vi)[k + 1]; p++) {
				region_point.points.emplace_back(p, j + region.rowstart);
			}
		}
	}
	region_point.area = region_point.points.size();
	//
	//insInfo("timeINS:数据转换为Region_Points, %.3f ms", insTime2(&tm0));
	return true;
}




bool InsBlobConnection::TransToRegion(const vector<Region_Points>& region_points, vector<Region>& regions) {
	regions.clear();
	//
	for (const Region_Points&element : region_points) {
		vector<int> rownums;
		map<int, vector<int>> points_sort;
		map<int, vector<int>>::iterator iter;
		//【整理点集】
		for (const cv::Point& p : element.points) {
			iter = points_sort.find(p.y);
			if (iter != points_sort.end()) {
				iter->second.push_back(p.x);
			}
			else {
				points_sort[p.y] = { p.x };
				rownums.push_back(p.y);
			}
		}
		std::sort(rownums.begin(), rownums.end());
		//【整理游程】
		Region region;
		region.rowstart = rownums.front();
		region.rowend = rownums.back();
		region.area = element.area;
		for (int &r: rownums) {
			vector<int> colnums;
			std::sort(points_sort[r].begin(), points_sort[r].end());
			//
			for (int i = 0; i < points_sort[r].size();i++) {
				if (i==0) {
					colnums.push_back(points_sort[r][i]);
					continue;
				}
				if (points_sort[r][i] - points_sort[r][i - 1] != 1) {
					colnums.push_back(points_sort[r][i - 1]);
					colnums.push_back(points_sort[r][i]);
				}
				if (i == points_sort[r].size()-1) {
					colnums.push_back(points_sort[r][i]);
					continue;
				}

			}
			region.col_informations.push_back(colnums);
		}



	}
	return true;
}



bool InsBlobConnection::TransToRegion(const Region_Points& region_point, Region& region) {
	
	vector<int> rownums;
	map<int, vector<int>> points_sort;
	map<int, vector<int>>::iterator iter;
	//【整理点集】
	for (const cv::Point& p : region_point.points) {
		iter = points_sort.find(p.y);
		if (iter != points_sort.end()) {
			iter->second.push_back(p.x);
		}
		else {
			points_sort[p.y] = { p.x };
			rownums.push_back(p.y);
		}
	}
	std::sort(rownums.begin(), rownums.end());
	//【整理游程】
	region.rowstart = rownums.front();
	region.rowend = rownums.back();
	region.area = region_point.area;
	region.col_informations.clear();
	for (int &r : rownums) {
		vector<int> colnums;
		std::sort(points_sort[r].begin(), points_sort[r].end());
		//
		for (int i = 0; i < points_sort[r].size(); i++) {
			if (i == 0) {
				colnums.push_back(points_sort[r][i]);
				continue;
			}
			if (points_sort[r][i] - points_sort[r][i - 1] != 1) {
				colnums.push_back(points_sort[r][i - 1]);
				colnums.push_back(points_sort[r][i]);
			}
			if (i == points_sort[r].size() - 1) {
				colnums.push_back(points_sort[r][i]);
				continue;
			}

		}
		region.col_informations.push_back(colnums);
	}

	return true;
}



//[6]辅助函数：绘制结果
void InsBlobConnection::DrawConnection(cv::Mat& ImageDisp, vector<Region>& connections) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int i = 0; i < connections.size(); i++) {
		for (int j = 0; j < connections[i].col_informations.size(); j++) {
			for (int k = 0; k < connections[i].col_informations[j].size(); k += 2) {
				for (int p = connections[i].col_informations[j][k]; p <= connections[i].col_informations[j][k + 1]; p++) {
					ImageDisp.at <uchar>(connections[i].rowstart + j, p) = max(i % 255, 1);
				}
			}
		}
	}
	return;
}



void InsBlobConnection::DrawConnection(cv::Mat& ImageDisp, Region& connection) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int j = 0; j < connection.col_informations.size(); j++) {
		for (int k = 0; k < connection.col_informations[j].size(); k += 2) {
			for (int p = connection.col_informations[j][k]; p <= connection.col_informations[j][k + 1]; p++) {
				ImageDisp.at <uchar>(connection.rowstart + j, p) = 255;
			}
		}
	}
	return;
}