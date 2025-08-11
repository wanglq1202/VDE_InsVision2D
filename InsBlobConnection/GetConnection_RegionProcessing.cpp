#include "pch.h"
#include "InsBlobConnection.h"



/////////////////union1
bool InsBlobConnection::union1(const vector<Region_Points>& connectionsInput, Region_Points& connectionOutput) {
	////【实现1】无序点集
	//auto tm0 = insTime(0);
	////
	//connectionOutput.points.clear();
	//connectionOutput.area = 0;
	//for (Region_Points&element: connectionsInput) {
	//	connectionOutput.points.insert(connectionOutput.points.end(), element.points.begin(), element.points.end());
	//	connectionOutput.area += element.area;
	//}
	////
	//insInfo("timeINS：计算union, %.3f ms", insTime2(&tm0));
	//return true;




	//【实现2】有序点集
	map<int,vector<int>> points_sort;
	map<int, vector<int>>::iterator iter;
	vector<int> rownums;
	for (const Region_Points&element : connectionsInput) {
		for (const cv::Point& p:element.points) {
			iter = points_sort.find(p.y);
			if (iter!= points_sort.end()) {
				iter->second.push_back(p.x);
			}
			else {
				points_sort[p.y] = { p.x };
				rownums.push_back(p.y);
			}
		}
	}
	//
	connectionOutput.points.clear();
	connectionOutput.area = 0;
	//
	std::sort(rownums.begin(), rownums.end());
	for (int& r: rownums) {
		std::sort(points_sort[r].begin(), points_sort[r].end());
		for (int& c : points_sort[r]) {
			connectionOutput.points.emplace_back(c,r);
			connectionOutput.area++;
		}
	}
	return true;
}

auto predicate = [](int value) {
	return 1;  
};

bool InsBlobConnection::union1(const vector<Region>& connectionsInput, Region& connectionOutput) {

	//[0]计算connectionsInput中出现的最大行号
	int rowmax = INT_MIN;
	int rowmin = INT_MAX;
	for (const Region&element : connectionsInput) {
		if (element.rowend>rowmax) {
			rowmax = element.rowend;
		}
		if (element.rowstart <rowmin) {
			rowmin = element.rowstart;
		}
	}



	//[1]统计connectionsInput中所有出现过的行号对应的connectionsInput索引
	vector<vector<int>> rownums_all(rowmax+1);       //一个行号对应-->包含当前行号元素的connectionsInput索引号
	for (int i = 0; i < connectionsInput.size(); i++) {
		for (int r = connectionsInput[i].rowstart; r <= connectionsInput[i].rowend; r++) {
			rownums_all[r].push_back(i);
		}
	}


	//insInfo("union1-1, %.3f ms", insTime2(&tm0));


	//[2]处理每一行数据,把参与合并的所有连通域在本行内0、1信息汇总
	connectionOutput.area = 0;
	connectionOutput.col_informations.clear();
	connectionOutput.rowstart = rowmin;
	connectionOutput.rowend = rowmax;
	//
	vector<bool>::iterator it;
	vector<int>* vn = nullptr;
	//
	for (int r = rowmin; r <=rowmax; r++) {
		//[2-1]空白行处理
		vn = &rownums_all[r];
		if (vn->size()==0) {
			connectionOutput.col_informations.push_back({});
			continue;
		}



		//[2-2]计算当前行最大的列号和
		int maxcol = INT_MIN;
		int maxtemp;
		int mincol = INT_MAX;
		int mintemp;
		for (int j = 0; j < vn->size(); j++) {
			maxminelement(connectionsInput[(*vn)[j]].col_informations[r - connectionsInput[(*vn)[j]].rowstart], maxtemp, mintemp);
			maxcol = max(maxtemp, maxcol);
			mincol = min(mintemp, mincol);
		}



		//[2-3]统计当前行0、1分布
		vector<bool> elements(maxcol-mincol + 1,false);
		it = elements.begin();
		//
		for (int j = 0; j < vn->size(); j++) {
			//connectionsInput[j]中在本行中有run
			const vector<int>& colnums = connectionsInput[(*vn)[j]].col_informations[r - connectionsInput[(*vn)[j]].rowstart];
			for (int m = 0; m < colnums.size(); m += 2) {
				//[实现1]
				std::fill(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, 1);

				//[实现2]
				//std::transform(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, it + colnums[m] - mincol, [](int value) {
				//	return true; 
				//});

				//[实现3]
				//std::replace_if(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, predicate, true);
			}
		}



		//[2-4]整理当前行的游程情况
		vector<int> runnow;
		if (elements[0] == 1) {
			runnow.push_back(mincol);
		}
		for (int j = 0; j < maxcol - mincol; j++) {
			if (elements[j] == 0 && elements[j + 1] == 1) {
				runnow.push_back(j + mincol + 1);
				continue;
			}
			if (elements[j] == 1 && elements[j + 1] == 0) {
				connectionOutput.area += (j + mincol - runnow.back() + 1);
				runnow.push_back(j + mincol);
				continue;
			}
		}
		if (elements[maxcol - mincol] == 1) {
			connectionOutput.area += (maxcol + mincol - runnow.back() + 1);
			runnow.push_back(maxcol);
		}
		//
		connectionOutput.col_informations.push_back(runnow);
	}
	//
	//insInfo("union1-2, %.3f ms", insTime2(&tm0));
	return true;

}




/////////////////connection

bool InsBlobConnection::connection(Region_Points connectionInput__, vector<Region_Points>& connections__) {

	Region connectionInput;
	this->TransToRegion(connectionInput__, connectionInput);

	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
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
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
			runendtemp_1 = runendtemp + 1;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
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
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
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
	vector<Region> connections;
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



	this->TransToRegion_Points(connections, connections__);

	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}




bool InsBlobConnection::connection(Region connectionInput, vector<Region>& connections) {

	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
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
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend;r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r- connectionInput.rowstart].size();j+=2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
			runendtemp_1 = runendtemp + 1;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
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
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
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





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}




bool InsBlobConnection::connection(const vector<Region>& connectionInputs, vector<Region>& connections) {
	connections.clear();
	if (connectionInputs.size()==0) {
		return true;
	}
	
	//
	Region connectionInput;
	this->union1(connectionInputs, connectionInput);



	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                            //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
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
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
			runendtemp_1 = runendtemp + 1;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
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
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r]= (thisrow_indexruns);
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





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}




bool InsBlobConnection::connection_4(Region connectionInput, vector<Region>& connections) {

	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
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
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp ;   //runstarttemp-1
			runendtemp_1 = runendtemp;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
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
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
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





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}








/////////////////union2
bool InsBlobConnection::union2(const vector<Region_Points>& connectionsInput1, const vector<Region_Points>& connectionsInput2, Region_Points& connectionOutput) {
	vector<Region_Points>  connectionsInput = connectionsInput1;
	connectionsInput.insert(connectionsInput.end(), connectionsInput2.begin(), connectionsInput2.end());
	//
	return this->union1(connectionsInput, connectionOutput);
}




bool InsBlobConnection::union2(const vector<Region>& connectionsInput1,const vector<Region>& connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput1;
	connectionsInput.insert(connectionsInput.end(), connectionsInput2.begin(), connectionsInput2.end());
	//
	return this->union1(connectionsInput, connectionOutput);
}



bool InsBlobConnection::union2(const Region& connectionsInput1, const vector<Region>& connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput2;
	connectionsInput.push_back(connectionsInput1);
	//
	return this->union1(connectionsInput, connectionOutput);
}


bool InsBlobConnection::union2(const vector<Region>& connectionsInput1, const Region& connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput1;
	connectionsInput.push_back(connectionsInput2);
	//
	return this->union1(connectionsInput, connectionOutput);
}


bool InsBlobConnection::union2(const Region& connectionsInput1, const Region& connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = { connectionsInput1 ,connectionsInput2};
	//
	return this->union1(connectionsInput, connectionOutput);
}



/////////////////get_holes
bool InsBlobConnection::countmaxmin_rownum_colnum(Region connectionsInput1, int& minrownum, int& maxrownum, int& mincolnum, int& maxcolnum) {
	cv::Rect rect = this->countimageboundingbox(connectionsInput1);
	minrownum = rect.y;
	maxrownum = rect.y + rect.height;
	mincolnum = rect.x;
	maxcolnum = rect.x + rect.width;
	return true;

}




bool InsBlobConnection::getholes(const vector<Region>& connectionsInput1, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]Union
	Region connectionsInput1_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	//小于3行的blob不会存在孔洞
	if (connectionsInput1_union1.area < 3) {
		return true;
	}
	//insInfo("timeholes-0, %.3f ms", insTime2(&tm0));


	//[2]计算当前union后区域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput1_union1, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("timeholes-1, %.3f ms", insTime2(&tm0));


	//[3]提取当前的子连通域的最小外接矩形中的所有空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput1_union1.rowstart; r <= connectionsInput1_union1.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput1_union1.col_informations[r - connectionsInput1_union1.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}

	//insInfo("timeholes-2, %.3f ms", insTime2(&tm0));


	//[4]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);

	//insInfo("timeholes-3, %.3f ms", insTime2(&tm0));
	vector<Region> connectionOutput1;
	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutput1.push_back(connectionHolestemp[j]);
	}

	//insInfo("timeholes-4, %.3f ms", insTime2(&tm0));


	//[5]Connection
	connection(connectionOutput1, connectionOutput);

	
	//insInfo("timeholes-5, %.3f ms", insTime2(&tm0));
	return true;
}




bool InsBlobConnection::getholes(Region connectionsInput1_union1, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();


	//[1]小于3行的blob不会存在孔洞
	if (connectionsInput1_union1.area < 3) {
		return true;
	}


	//[1]计算当前子连通域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput1_union1, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("timeholes-1, %.3f ms", insTime2(&tm0));


	//[2]提取当前的子连通域的最小外接矩形中的空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput1_union1.rowstart; r <= connectionsInput1_union1.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput1_union1.col_informations[r - connectionsInput1_union1.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}

	//insInfo("timeholes-2, %.3f ms", insTime2(&tm0));


	//[3]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);

	//insInfo("timeholes-3-1, %.3f ms", insTime2(&tm0));

	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutput.push_back(connectionHolestemp[j]);
	}

	//insInfo("timeholes-3-2, %.3f ms", insTime2(&tm0));


	////
	connection(connectionOutput, connectionOutput);
	////insInfo("timeholes, %.3f ms", insTime2(&tm0));
	return true;
}




///////////////fill_up

//【关键基函数】

//bool Connection::fill_up(Region connectionsInput, Region& connectionOutput) {
//	auto tm0 = insTime(0);
//	//计算当前区域的最大行号、最小行号、最大列号、最小列号
//	int minrownum, maxrownum, mincolnum, maxcolnum;
//	if (this->countmaxmin_rownum_colnum(connectionsInput, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
//		return true;
//	}
//
//
//	//[1]将connectionsInput转换为colMajor的形式
//	Region_colMajor connectionsInput_colMajor;
//	//
//	Region_Points connectionsInput_temp;
//	this->TransToRegion_Points(connectionsInput, connectionsInput_temp);
//
//	insInfo("timetrans0, %.3f ms", insTime2(&tm0));
//	vector<vector<int>> colinformations(maxcolnum- mincolnum+1);
//	for (cv::Point& p:connectionsInput_temp.points) {
//		colinformations[p.x - mincolnum].push_back(p.y);
//	}
//	connectionsInput_colMajor.area = connectionsInput.area;
//	connectionsInput_colMajor.colstart = mincolnum;
//	connectionsInput_colMajor.colend = maxcolnum;
//	connectionsInput_colMajor.row_informations.resize(maxcolnum - mincolnum + 1);
//	int index = 0;
//	for (vector<int>&v : colinformations) {
//		vector<int>& r_info = connectionsInput_colMajor.row_informations[index];
//		if (v.size()>0) {
//			r_info.push_back(v[0]);
//			for (int i = 0; i < v.size();i++) {
//				if () {
//
//				}
//			}
//		}
//		index++;
//	}
//
//
//
//
//	insInfo("timetrans1, %.3f ms", insTime2(&tm0));
//	//
//	//vector<int> colnums;
//	//map<int, vector<int>> points_sort;
//	//map<int, vector<int>>::iterator iter;
//	////【整理点集】
//	//for (const cv::Point& p : connectionsInput_temp.points) {
//	//	iter = points_sort.find(p.x);
//	//	if (iter != points_sort.end()) {
//	//		iter->second.push_back(p.y);
//	//	}
//	//	else {
//	//		points_sort[p.x] = { p.y };
//	//		colnums.push_back(p.x);
//	//	}
//	//}
//	//std::sort(colnums.begin(), colnums.end());
//	//insInfo("timetrans2, %.3f ms", insTime2(&tm0));
//	////【整理游程】
//	//connectionsInput_colMajor.colstart = colnums.front();
//	//connectionsInput_colMajor.colend = colnums.back();
//	//connectionsInput_colMajor.area = connectionsInput_temp.area;
//	//connectionsInput_colMajor.row_informations.clear();
//	//for (int &c : colnums) {
//	//	vector<int> rownums;
//	//	std::sort(points_sort[c].begin(), points_sort[c].end());
//	//	//
//	//	for (int i = 0; i < points_sort[c].size(); i++) {
//	//		if (i == 0) {
//	//			rownums.push_back(points_sort[c][i]);
//	//			continue;
//	//		}
//	//		if (points_sort[c][i] - points_sort[c][i - 1] != 1) {
//	//			rownums.push_back(points_sort[c][i - 1]);
//	//			rownums.push_back(points_sort[c][i]);
//	//		}
//	//		if (i == points_sort[c].size() - 1) {
//	//			rownums.push_back(points_sort[c][i]);
//	//			continue;
//	//		}
//	//	}
//	//	connectionsInput_colMajor.row_informations.push_back(rownums);
//	//}
//
//
//
//	connectionsInput_colMajor.area = connectionsInput.area;
//	connectionsInput_colMajor.colstart = mincolnum;
//	connectionsInput_colMajor.colend = maxcolnum;
//	connectionsInput_colMajor.row_informations.resize(maxcolnum - mincolnum + 1);
//	for (int c = connectionsInput_colMajor.colstart; c <= connectionsInput_colMajor.colend; c++) {
//		vector<int>& row_informations_now = connectionsInput_colMajor.row_informations[c - connectionsInput_colMajor.colstart];
//		//遍历connectionsInput的每一行，根据当前列在当前行是0还是1对row_informations赋值
//		vector<int> elements;
//		for (int r = connectionsInput.rowstart; r <= connectionsInput.rowend; r++) {
//			//实现1
//			//
//			vector<int>& col_informations_now = connectionsInput.col_informations[r - connectionsInput.rowstart];
//			//判断c在当前行是0还是1
//			int flag = 0;
//			for (int k = 0; k < col_informations_now.size();k+=2) {
//				if (col_informations_now[k] > c) {
//					break;
//				}
//				else{
//					if (col_informations_now[k + 1] >= c) {
//						flag = 1;
//						break;
//					}
//				}
//			}
//			elements.push_back(flag);
//		}
//		//整理element
//		if (elements[0] == 1) {
//			row_informations_now.push_back(0+ connectionsInput.rowstart);
//		}
//		for (int j = 1; j < elements.size() - 1; j++) {
//			if (elements[j] == 0 && elements[j + 1] == 1) {
//				row_informations_now.push_back(j + 1+ connectionsInput.rowstart);
//				continue;
//			}
//			if (elements[j] == 1 && elements[j + 1] == 0) {
//				row_informations_now.push_back(j+ connectionsInput.rowstart);
//				continue;
//			}
//		}
//		if (elements[elements.size() - 1] == 1) {
//			row_informations_now.push_back(elements.size() - 1+ connectionsInput.rowstart);
//		}
//	}
//
//	//[2]
//
//
//
//	insInfo("timetrans3, %.3f ms", insTime2(&tm0));
//	return true;
//}



bool InsBlobConnection::fill_up(Region connectionsInput, Region& connectionOutput) {

	//[1]计算当前区域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("fill_up-1, %.3f ms", insTime2(&tm0));



	//[2]提取当前的子连通域的最小外接矩形中的所有空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput.rowstart; r <= connectionsInput.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput.col_informations[r - connectionsInput.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}
	//insInfo("fill_up-2, %.3f ms", insTime2(&tm0));



	//Mat display(maxrownum, maxcolnum,CV_8UC1);
	//this->DrawConnection(display, connectionInside);




	//[3]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);


	//insInfo("fill_up-3, %.3f ms", insTime2(&tm0));

	//
	vector<Region> connectionOutputs{ connectionsInput };
	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutputs.push_back(connectionHolestemp[j]);
	}

	//insInfo("fill_up-4, %.3f ms", insTime2(&tm0));


	//[4]
	this->union1(connectionOutputs, connectionOutput);


	//insInfo("fill_up-5, %.3f ms", insTime2(&tm0));

	return true;
}



bool InsBlobConnection::fill_up(const vector<Region>& connectionsInput, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]Union
	Region connectionsInput1_union1;
	this->union1(connectionsInput, connectionsInput1_union1);


	//[2]
	Region connectionsInput1_union1_fill;
	this->fill_up(connectionsInput1_union1, connectionsInput1_union1_fill);


	//[3]Connection
	this->connection(connectionsInput1_union1_fill, connectionOutput);

	return true;
}



bool InsBlobConnection::fill_up_h(const vector<Region>& connectionsInput, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]
	for (int i = 0; i < connectionsInput.size(); i++) {
		Region regionresulttemp;
		this->fill_up(connectionsInput[i], regionresulttemp);
		connectionOutput.push_back(regionresulttemp);
	}

	return true;
}




/////////////////difference

//【关键基函数】
bool InsBlobConnection::difference(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput) {
	//【1】
	//统计connectionsInput2_union1中出现的最小行号、最大行号
	int rowmin_2_union = connectionsInput2.rowstart;
	int rowmax_2_union = connectionsInput2.rowend;
	//
	if (connectionsInput2.col_informations.size() < 1) {
		connectionOutput = { connectionsInput1 };
		return true;
	}


	//【2】计算差值
	connectionOutput.clear();
	//【2-1】统计connectionsInput1覆盖的最小和最大行号
	int rowmin, rowmax, colmin, colmax;
	if (this->countmaxmin_rownum_colnum(connectionsInput1, rowmin, rowmax, colmin, colmax) == false) {
		return true;
	}

	//【2-2】如果当前connectionsInput1[a]从行数上与connectionsInput2_union1完全无交集，直接全部保存退出
	if (rowmax< rowmin_2_union || rowmin>rowmax_2_union) {
		connectionOutput.push_back(connectionsInput1);
		return true;
	}
	//【2-3】
	Region result_a;
	result_a.rowstart = -1;
	result_a.rowend = -1;
	for (int r = connectionsInput1.rowstart; r <= connectionsInput1.rowend; r++) {
		vector<int>& cols_2 = connectionsInput2.col_informations[r - rowmin_2_union];
		const vector<int>& cols_1 = connectionsInput1.col_informations[r - rowmin];

		if (r< rowmin_2_union || r>rowmax_2_union || cols_2.size() == 0) {
			//当connectionsInput2_union1中不存在当前行号时
			if (result_a.rowstart == -1) {
				result_a.rowstart = r;
				result_a.rowend = r;
				result_a.col_informations.push_back(connectionsInput1.col_informations[r - connectionsInput1.rowstart]);
			}
			else {
				result_a.rowend = r;
				result_a.col_informations.push_back(connectionsInput1.col_informations[r - connectionsInput1.rowstart]);
			}
			continue;
		}
		else {
			//当connectionsInput2_union1中存在当前行号时
			//[0]计算connectionsInput1[a]在当前行的最大列号
			int colmin, colmax;
			maxminelement(cols_1, colmax, colmin);
			//[1]
			vector<int> elements(colmax + 1);
			for (int i = 0; i < cols_1.size(); i += 2) {
				for (int j = cols_1[i]; j <= cols_1[i + 1]; j++) {
					elements[j] = 1;
				}
			}
			//[2]
			for (int i = 0; i < cols_2.size(); i += 2) {
				for (int j = max(colmin, cols_2[i]); j <= min(cols_2[i + 1], colmax); j++) {
					elements[j] = 0;
				}
			}
			//[3]整理当前行的游程情况
			vector<int> runnow;
			if (elements[0] == 1) {
				runnow.push_back(0);
			}
			for (int j = 1; j < elements.size() - 1; j++) {
				if (elements[j] == 0 && elements[j + 1] == 1) {
					runnow.push_back(j + 1);
					continue;
				}
				if (elements[j] == 1 && elements[j + 1] == 0) {
					runnow.push_back(j);
					continue;
				}
			}
			if (elements[elements.size() - 1] == 1) {
				runnow.push_back(elements.size() - 1);
			}

			//[5]保存当前行结果
			if (runnow.size() > 0) {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
			}
			else {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
			}
		}
	}
	//
	if (result_a.col_informations.size() > 0) {
		connectionOutput.push_back(result_a);
	}


	//【2-4】
	this->connection(connectionOutput, connectionOutput);


	return true;
}

//bool Connection::difference(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<Region>& connectionOutput) {
//
//	//【1】
//	Region connectionsInput2_union1;
//	this->union1(connectionsInput2, connectionsInput2_union1);
//	//统计connectionsInput2_union1中出现的最小行号、最大行号
//	int rowmin_2_union = connectionsInput2_union1.rowstart;
//	int rowmax_2_union = connectionsInput2_union1.rowend;
//	//
//	if (connectionsInput2_union1.col_informations.size()<1) {
//		connectionOutput = connectionsInput1;
//		return true;
//	}
//
//
//	//【2】计算差值
//	connectionOutput.clear();
//	for (int a = 0; a < connectionsInput1.size(); a++) {
//		//【2-1】统计connectionsInput1[a]覆盖的最小和最大行号
//		int rowmin, rowmax, colmin,colmax;
//		if (this->countmaxmin_rownum_colnum(connectionsInput1[a], rowmin, rowmax, colmin, colmax) == false) {
//			continue;
//		}
//
//		//【2-2】如果当前connectionsInput1[a]从行数上与connectionsInput2_union1完全无交集，直接全部保存退出
//		if (rowmax< rowmin_2_union || rowmax>rowmax_2_union) {
//			connectionOutput.push_back(connectionsInput1[a]);
//			continue;
//		}
//		//【2-3】
//		Region result_a;
//		result_a.rowstart = -1;
//		result_a.rowend = -1;
//		for (int r = connectionsInput1[a].rowstart; r <= connectionsInput1[a].rowend; r++){
//			vector<int>& cols_2 = connectionsInput2_union1.col_informations[r- rowmin_2_union];
//			const vector<int>& cols_1 = connectionsInput1[a].col_informations[r - rowmin];
//
//			if (r< rowmin_2_union || r>rowmax_2_union || cols_2.size()==0) {
//				//当connectionsInput2_union1中不存在当前行号时
//				if (result_a.rowstart==-1) {
//					result_a.rowstart = r;
//					result_a.rowend = r;
//					result_a.col_informations.push_back(connectionsInput1[a].col_informations[r- connectionsInput1[a].rowstart]);
//				}
//				else {
//					result_a.rowend = r;
//					result_a.col_informations.push_back(connectionsInput1[a].col_informations[r - connectionsInput1[a].rowstart]);
//				}
//				continue;
//			}
//			else{
//				//当connectionsInput2_union1中存在当前行号时
//				//[0]计算connectionsInput1[a]在当前行的最大列号
//				int colmin, colmax;
//				maxminelement(cols_1, colmin, colmax);
//				//[1]
//				vector<int> elements(colmax + 1);
//				for (int i = 0; i < cols_1.size(); i += 2) {
//					for (int j = cols_1[i]; j <= cols_1[i + 1]; j++) {
//						elements[j] = 1;
//					}
//				}
//				//[2]
//				for (int i = 0; i < cols_2.size(); i += 2) {
//					for (int j = max(colmin, cols_2[i]); j <= min(cols_2[i+1], colmax); j++) {
//						elements[j] = 0;
//					}
//				}
//				//[3]整理当前行的游程情况
//				vector<int> runnow;
//				if (elements[0] == 1) {
//					runnow.push_back(0);
//				}
//				for (int j = 1; j < elements.size() - 1; j++) {
//					if (elements[j] == 0 && elements[j + 1] == 1) {
//						runnow.push_back(j + 1);
//						continue;
//					}
//					if (elements[j] == 1 && elements[j + 1] == 0) {
//						runnow.push_back(j);
//						continue;
//					}
//				}
//				if (elements[elements.size() - 1] == 1) {
//					runnow.push_back(elements.size() - 1);
//				}
//
//				//[5]保存当前行结果
//				if (runnow.size() > 0) {
//					if (result_a.rowstart == -1) {
//						result_a.rowstart = r;
//						result_a.rowend = r;
//						result_a.col_informations.push_back(runnow);
//					}
//					else {
//						result_a.rowend = r;
//						result_a.col_informations.push_back(runnow);
//					}
//
//				}
//			}
//		}
//		//
//		if (result_a.col_informations.size() > 0) {
//			connectionOutput.push_back(result_a);
//		}
//
//	}
//
//	return true;
//}

bool InsBlobConnection::difference(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();

	//
	Region connectionsInput1_union1, connectionsInput2_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	this->union1(connectionsInput2, connectionsInput2_union1);

	//
	difference(connectionsInput1_union1, connectionsInput2_union1, connectionOutput);

	return true;
}

//halcon风格的difference,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
bool InsBlobConnection::difference_h(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<vector<Region>>& connectionOutput) {
	connectionOutput.clear();
	Region  connectionsInput2_union1;
	this->union1(connectionsInput2, connectionsInput2_union1);
	//
	for (int i = 0; i < connectionsInput1.size(); i++) {
		vector<Region> connectionOutput_temp;
		this->difference(connectionsInput1[i], connectionsInput2_union1, connectionOutput_temp);
		//
		connectionOutput.push_back(connectionOutput_temp);
	}
	return true;
}




/////////////////intersection

//【关键基函数】
bool InsBlobConnection::intersection(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();


	//【1】
	int rowmin_2_union = connectionsInput2.rowstart;
	int rowmax_2_union = connectionsInput2.rowend;
	//
	if (connectionsInput1.col_informations.size() < 1 || connectionsInput2.col_informations.size() < 1) {
		connectionOutput = {};
		return true;
	}


	//【2】计算交集
	connectionOutput.clear();
	//【2-1】统计connectionsInput1覆盖的最小和最大行号
	int rowmin, rowmax, colmin, colmax;
	if (this->countmaxmin_rownum_colnum(connectionsInput1, rowmin, rowmax, colmin, colmax) == false) {
		return true;
	}

	//【2-2】如果当前connectionsInput1从行数上与connectionsInput2_union1完全无交集，结果置空退出
	if (rowmax< rowmin_2_union || rowmin>rowmax_2_union) {
		connectionOutput = {};
		return true;
	}


	//【2-3】
	Region result_a;
	result_a.rowstart = -1;
	result_a.rowend = -1;
	for (int r = connectionsInput1.rowstart; r <= connectionsInput1.rowend; r++) {
		vector<int>& cols_2 = connectionsInput2.col_informations[r - rowmin_2_union];
		const vector<int>& cols_1 = connectionsInput1.col_informations[r - rowmin];
		//
		if (r< rowmin_2_union || r>rowmax_2_union || cols_2.size() == 0) {
			//当connectionsInput2_union1中不存在当前行号时
			if (result_a.rowstart != -1) {
				result_a.rowend = r;
				result_a.col_informations.push_back({});
			}
			continue;
		}
		else {
			//当connectionsInput2_union1中存在当前行号时
			//[0]计算connectionsInput1[a]在当前行的最大列号
			int colmin, colmax;
			maxminelement(cols_1, colmax, colmin);
			//[1]
			vector<int> elements(colmax + 1);
			for (int i = 0; i < cols_1.size(); i += 2) {
				for (int j = cols_1[i]; j <= cols_1[i + 1]; j++) {
					elements[j] += 1;
				}
			}
			//[2]
			for (int i = 0; i < cols_2.size(); i += 2) {
				for (int j = max(colmin, cols_2[i]); j <= min(cols_2[i + 1], colmax); j++) {
					elements[j] += 1;
				}
			}
			//[3]整理当前行的游程情况
			vector<int> runnow;
			if (elements[0] == 2) {
				runnow.push_back(0);
			}
			for (int j = 1; j < elements.size() - 1; j++) {
				if (elements[j] !=2 && elements[j + 1] == 2) {
					runnow.push_back(j + 1);
					continue;
				}
				if (elements[j] == 2 && elements[j + 1] !=2) {
					runnow.push_back(j);
					continue;
				}
			}
			if (elements[elements.size() - 1] == 2) {
				runnow.push_back(elements.size() - 1);
			}

			//[5]保存当前行结果
			if (runnow.size() > 0) {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
			}
			else {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
			}
		}
	}
	//
	if (result_a.col_informations.size() > 0) {
		connectionOutput.push_back(result_a);
	}


	//【2-4】
	this->connection(connectionOutput, connectionOutput);


	return true;
}




bool InsBlobConnection::intersection(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();
	//
	Region connectionsInput1_union1, connectionsInput2_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	this->union1(connectionsInput2, connectionsInput2_union1);
	//insInfo("intersection-1, %.3f ms", insTime2(&tm0));
	//
	intersection(connectionsInput1_union1, connectionsInput2_union1, connectionOutput);
	//insInfo("intersection-2, %.3f ms", insTime2(&tm0));

	return true;
}



bool InsBlobConnection::intersection_h(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<vector<Region>>& connectionOutput) {
	connectionOutput.clear();
	Region  connectionsInput2_union1;
	this->union1(connectionsInput2, connectionsInput2_union1);
	//
	for (int i = 0; i < connectionsInput1.size(); i++) {
		vector<Region> connectionOutput_temp;
		this->intersection(connectionsInput1[i], connectionsInput2_union1, connectionOutput_temp);
		//
		connectionOutput.push_back(connectionOutput_temp);
	}
	return true;
}

