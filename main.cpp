#include <bits/stdc++.h>
#include <windows.h>

using namespace std;

vector<string> HAUIs;
vector<double> HAUIs_utility;

class UL
{
public:
    vector<int> tid;
    vector<double> iu;
    vector<double> ru;
};

class idn
{
public:
    string item;
    UL info;
};

int Item_pos(vector<string> &a, string &b);
bool isdelitem(string &a, vector<string> &b);
bool isdoneitem(idn &tmp, vector<idn> &Utility_List);
void HUIM(idn preul, vector<idn> ul, double minutil);
idn Join(idn &prefix, idn &X, idn &Y);
int iu_pos(int tid, vector<int> p_tid);

int main()
{

    Sleep(1000);

    string database("C://Users//Jim//CLionProjects//HUI-Miner-v2//database2.txt");
    int Tid, Quantity;
    string Item;

    vector<int> row_tid, row_quantity;
    vector<string> row_item;
    vector<vector<int>> tid_quantity;

    ifstream input(database);
    if (!input.is_open())
    {
        cerr << "Could not open the file - '" << database << "'" << endl;
        // system("pause");
        return EXIT_FAILURE;
    }

    while (input >> Tid >> Item >> Quantity)
    {
        row_tid.push_back(Tid);
        row_item.push_back(Item);
        row_quantity.push_back(Quantity);
    }
    tid_quantity.push_back(row_tid);
    tid_quantity.push_back(row_quantity);
    input.close();

    cout << "Tid :" << endl;

    for (int i = 0; i < tid_quantity[0].size(); i++)
    {
        cout << tid_quantity[0][i] << endl;
    }

    cout << "Item :" << endl;

    for (int i = 0; i < row_item.size(); i++)
    {
        cout << row_item[i] << endl;
    }

    cout << "Quantity : " << endl;

    for (int i = 0; i < tid_quantity[1].size(); i++)
    {
        cout << tid_quantity[1][i] << endl;
    }

    string ext_database("C://Users//Jim//CLionProjects//HUI-Miner-v2//external_utility_database2.txt");
    double utility;
    vector<string> ext_item;
    vector<double> ext_utility;

    ifstream ext_input(ext_database);
    if (!ext_input.is_open())
    {
        cerr << "Could not open the file - '" << ext_database << "'" << endl;
        // system("pause");
        return EXIT_FAILURE;
    }

    while (ext_input >> Item >> utility)
    {
        ext_item.push_back(Item);
        ext_utility.push_back(utility);
    }
    ext_input.close();

    cout << "Item :" << endl;

    for (int i = 0; i < ext_item.size(); i++)
    {
        cout << ext_item[i] << endl;
    }

    cout << "utility :" << endl;

    for (int i = 0; i < ext_utility.size(); i++)
    {
        cout << ext_utility[i] << endl;
    }

    // cout << "test : ";
    // cout << Item_pos(ext_item, ext_item[2]) << endl;

    vector<double> tu_list;
    vector<double> tmp_twu;
    vector<double> twu;
    double tmp, tu, tuD;

    tmp_twu.resize(ext_item.size(), 0);
    twu.resize(ext_item.size(), 0);

    // first scan database

    tu = 0;
    Tid = 1;
    tmp = 0;
    // Item_pos(row_item[i])
    for (int i = 0; i < row_tid.size(); i++)
    {
        if (Tid == row_tid[i])
        {
            tmp_twu[Item_pos(ext_item, row_item[i])] = 1;
            tu += ext_utility[Item_pos(ext_item, row_item[i])] * row_quantity[i];
        }
        else
        {
            tu_list.push_back(tu);
            for (int j = 0; j < tmp_twu.size(); j++)
            {
                twu[j] += tmp_twu[j] * tu;
            }
            tmp_twu.clear();
            tmp_twu.resize(ext_item.size(), 0);
            tmp_twu[Item_pos(ext_item, row_item[i])] = 1;
            tuD += tu;
            tu = 0;
            tu += ext_utility[Item_pos(ext_item, row_item[i])] * row_quantity[i];
        }
        Tid = row_tid[i];
    }
    tu_list.push_back(tu);
    for (int j = 0; j < tmp_twu.size(); j++)
    {
        twu[j] += tmp_twu[j] * tu;
    }
    tmp_twu.clear();
    tuD += tu;

    for (int i = 0; i < tu_list.size(); i++)
    {
        cout << tu_list[i] << " ";
    }
    cout << endl
         << tuD << endl;

    for (int i = 0; i < twu.size(); i++)
    {
        cout << twu[i] << " ";
    }
    cout << endl;

    double minUtility = tuD * 0.31; // tuD * 0.31

    vector<string> reori_item;
    vector<string> del_item;
    vector<double>().swap(tmp_twu);
    for (int i = 0; i < twu.size(); i++)
    {
        if (twu[i] >= minUtility)
        {
            tmp_twu.push_back(twu[i]);
            reori_item.push_back(ext_item[i]);
        }
        if (twu[i] < minUtility)
        {
            del_item.push_back(ext_item[i]);
        }
    }

    for (int i = 0; i < del_item.size(); i++)
    {
        cout << "del_item : " << del_item[i] << " ";
    }
    cout << endl;

    double sort_val;
    string sort_str;
    for (int i = 1, j; i != tmp_twu.size(); ++i)
    {
        sort_val = tmp_twu[i];
        sort_str = reori_item[i];
        j = i - 1;
        while ((j >= 0) && (tmp_twu[j] > sort_val))
        {
            tmp_twu[j + 1] = tmp_twu[j];
            reori_item[j + 1] = reori_item[j];
            j--;
        }
        tmp_twu[j + 1] = sort_val;
        reori_item[j + 1] = sort_str;
    }

    for (int i = 0; i < tmp_twu.size(); i++)
    {
        cout << "twu: " << reori_item[i] << " : " << tmp_twu[i] << " ";
    }
    cout << endl;

    // second scan

    vector<idn> Utility_List;

    for (int i = 0; i < row_tid.size(); i++)
    {
        idn tmp;
        if (isdelitem(row_item[i], del_item))
        {
            continue;
        }
        else
        {
            tmp.item = row_item[i];
            tmp.info.tid.push_back(row_tid[i]);
            tmp.info.iu.push_back(ext_utility[Item_pos(ext_item, row_item[i])] * row_quantity[i]);
            tmp.info.ru.push_back(0);
            // cout << row_tid[i] << ":" << row_item[i] << endl;
        }
        if (isdoneitem(tmp, Utility_List))
        {
            for (int j = 0; j < Utility_List.size(); j++)
            {
                if (tmp.item == Utility_List[j].item)
                {
                    Utility_List[j].info.tid.push_back(row_tid[i]);
                    Utility_List[j].info.iu.push_back(ext_utility[Item_pos(ext_item, row_item[i])] * row_quantity[i]);
                    Utility_List[j].info.ru.push_back(0);
                }
            }
        }
        else
        {
            Utility_List.push_back(tmp);
        }
    }

    for (int i = 0; i < Utility_List.size(); i++)
    {
        cout << Utility_List[i].item << " : " << endl;
        for (int j = 0; j < Utility_List[i].info.tid.size(); j++)
        {
            cout << Utility_List[i].info.tid[j];
            cout << Utility_List[i].info.iu[j];
            cout << Utility_List[i].info.ru[j];
        }
        cout << endl;
    }

    vector<idn> re_ul;
    for (int i = 0; i < reori_item.size(); i++)
    {
        for (int j = 0; j < Utility_List.size(); j++)
        {
            if (Utility_List[j].item == reori_item[i])
            {
                re_ul.push_back(Utility_List[j]);
                swap(*(begin(Utility_List) + i + 1), *(end(Utility_List) - 1));
                break;
            }
        }
    }
    cout << "--------------" << endl;
    for (int i = 0; i < re_ul.size(); i++)
    {
        cout << re_ul[i].item << ":" << endl;
        for (int j = 0; j < re_ul[i].info.tid.size(); j++)
        {
            cout << re_ul[i].info.tid[j];
            cout << re_ul[i].info.iu[j];
            cout << re_ul[i].info.ru[j];
        }
        cout << endl;
    }

    // ru
    for (int i = 0; i < re_ul.size(); i++)
    {
        for (int j = 0; j < re_ul[i].info.ru.size(); j++)
        {
            for (int k = i + 1; k < re_ul.size(); k++)
            {
                for (int l = 0; l < re_ul[k].info.ru.size(); l++)
                {
                    if (re_ul[k].info.tid[l] == re_ul[i].info.tid[j])
                    {
                        re_ul[i].info.ru[j] += re_ul[k].info.iu[l];
                        break;
                    }
                }
            }
        }
    }

    cout << "--------------" << endl;
    for (int i = 0; i < re_ul.size(); i++)
    {
        cout << re_ul[i].item << ":" << endl;
        for (int j = 0; j < re_ul[i].info.tid.size(); j++)
        {
            cout << re_ul[i].info.tid[j];
            cout << re_ul[i].info.iu[j];
            cout << re_ul[i].info.ru[j];
        }
        cout << endl;
    }

    idn preul;
    HUIM(preul, re_ul, minUtility);

    cout << endl;
    cout << "HAUIs :" << endl;

    for (int i = 0; i < HAUIs.size(); i++)
    {
        cout << HAUIs[i] << " : " << HAUIs_utility[i] << endl;
    }

    //system("pause");
}

void HUIM(idn preul, vector<idn> ul, double minutil)
{
    for (int i = 0; i < ul.size(); i++)
    {
        double sum = 0;
        double iuru = 0;
        for (int j = 0; j < ul[i].info.iu.size(); j++)
        {
            sum += ul[i].info.iu[j];
            iuru += (ul[i].info.iu[j] + ul[i].info.ru[j]);
        }
        if (sum >= minutil)
        {
            HAUIs.push_back(ul[i].item);
            HAUIs_utility.push_back(sum);
        }
        if (iuru >= minutil)
        {
            vector<idn> exul;
            for (int j = i + 1; j < ul.size(); j++)
            {
                exul.push_back(Join(preul, ul[i], ul[j]));
            }
            HUIM(ul[i], exul, minutil);
        }
    }
}

int Item_pos(vector<string> &a, string &b)
{
    int pos;
    for (int i = 0; i < a.size(); i++)
    {
        if (a[i] == b)
        {
            pos = i;
            break;
        }
    }
    return pos;
}

bool isdelitem(string &a, vector<string> &b)
{
    bool flag = false;
    for (int i = 0; i < b.size(); i++)
    {
        if (a == b[i])
        {
            flag = true;
        }
    }
    return flag;
}

bool isdoneitem(idn &tmp, vector<idn> &Utility_List)
{
    bool flag = false;
    for (int i = 0; i < Utility_List.size(); i++)
    {
        if (tmp.item == Utility_List[i].item)
        {
            flag = true;
        }
    }
    return flag;
}

idn Join(idn &prefix, idn &X, idn &Y)
{
    idn XY;
    if (X.info.tid.size() < Y.info.tid.size())
    {
        for (int i = 0, j = 0; i < X.info.tid.size();)
        {
            if (X.info.tid[i] < Y.info.tid[j])
            {
                i++;
            }
            if (X.info.tid[i] == Y.info.tid[j])
            {
                if (prefix.item.empty())
                {
                    XY.item = X.item + Y.item;
                    XY.info.tid.push_back(X.info.tid[i]);
                    XY.info.iu.push_back(X.info.iu[i] + Y.info.iu[j]);
                    XY.info.ru.push_back(Y.info.ru[j]);
                }
                else
                {
                    string str_xy = prefix.item;
                    string str_x = X.item;
                    string str_y = Y.item;
                    XY.item = str_xy + str_x.substr(str_x.find(str_xy) + str_xy.length()) + str_y.substr(str_y.find(str_xy) + str_xy.length());
                    // cout << str_xy << " + " << str_x << " + " << str_y << " = " << XY.item << endl;
                    // cout << ":::" << str_xy << " + " << str_x.substr(str_x.find(str_xy) + str_xy.length()) << " + " << str_y.substr(str_y.find(str_xy) + str_xy.length()) << " = " << XY.item << endl;
                    XY.info.tid.push_back(X.info.tid[i]);
                    XY.info.iu.push_back((X.info.iu[i] + Y.info.iu[j]) - prefix.info.iu[iu_pos(X.info.tid[i], prefix.info.tid)]);
                    XY.info.ru.push_back(Y.info.ru[j]);
                }
                i++;
                j++;
            }
            if (X.info.tid[i] > Y.info.tid[j])
            {
                j++;
            }
        }
    }
    else
    {
        for (int i = 0, j = 0; i < Y.info.tid.size();)
        {
            if (X.info.tid[i] < Y.info.tid[j])
            {
                i++;
            }
            if (X.info.tid[i] == Y.info.tid[j])
            {
                if (prefix.item.empty())
                {
                    XY.item = X.item + Y.item;
                    XY.info.tid.push_back(X.info.tid[i]);
                    XY.info.iu.push_back(X.info.iu[i] + Y.info.iu[j]);
                    XY.info.ru.push_back(Y.info.ru[j]);
                }
                else
                {
                    string str_xy = prefix.item;
                    string str_x = X.item;
                    string str_y = Y.item;
                    XY.item = str_xy + str_x.substr(str_x.find(str_xy) + str_xy.length()) + str_y.substr(str_y.find(str_xy) + str_xy.length());
                    // cout << str_xy << " + " << str_x << " + " << str_y << " = " << XY.item << endl;
                    // cout << ":::" << str_xy << " + " << str_x.substr(str_x.find(str_xy) + str_xy.length()) << " + " << str_y.substr(str_y.find(str_xy) + str_xy.length()) << " = " << XY.item << endl;
                    XY.info.tid.push_back(X.info.tid[i]);
                    XY.info.iu.push_back((X.info.iu[i] + Y.info.iu[j]) - prefix.info.iu[iu_pos(X.info.tid[i], prefix.info.tid)]);
                    XY.info.ru.push_back(Y.info.ru[j]);
                }
                i++;
                j++;
            }
            if (X.info.tid[i] > Y.info.tid[j])
            {
                j++;
            }
        }
    }
    return XY;
    // if (X.info.tid.size() > Y.info.tid.size()){}
    // else if (X.info.tid.size() == Y.info.tid.size()){}
    // else if (X.info.tid.size() < Y.info.tid.size()){}
}

int iu_pos(int tid, vector<int> p_tid)
{
    int pos;
    for (int i = 0; i < p_tid.size(); i++)
    {
        if (tid == p_tid[i])
        {
            pos = i;
            break;
        }
    }
    return pos;
}