//VEDIKA CHOUDHARY  UID:24006062
#include <iostream>
#include <fstream>

using namespace std;
class datarecord {
public:
    int age, income;
    float score;

    void sum(datarecord d[], int n) {
        int age_Sum = 0, income_Sum = 0;
        float score_Sum = 0;

        for (int i = 0; i < n; i++) {
            age_Sum = age_Sum + d[i].age;
            income_Sum = income_Sum + d[i].income;
            score_Sum = score_Sum + d[i].score;
        }

        cout << "\nSum:\n";
        cout << "Age Sum = " << age_Sum << endl;
        cout << "Income Sum = " << income_Sum << endl;
        cout << "Score Sum = " << score_Sum << endl;
    }

    void avg(datarecord d[], int n) {
        float age_avg = 0, income_avg = 0, score_avg = 0;

        
        for (int i = 0; i < n; i++) {
            age_avg = age_avg + d[i].age;
            income_avg = income_avg + d[i].income;
            score_avg = score_avg + d[i].score;
        }

        cout << "\nAverage:\n";
        cout << "Age Average = " << age_avg / n << endl;
        cout << "Income Average = " << income_avg / n << endl;
        cout << "Score Average = " << score_avg / n << endl;
    }
};

int main() {
    datarecord d[200], obj;
    ifstream file("data.csv");

    if (!file) {
        cout << "File not found!" << endl;
        return 0;
    }
    int n = 0;
    char comma;

    while (file >> d[n].age >> comma >> d[n].score >> comma >> d[n].income) {
    n++;
}

    file.close();

    cout << "No.\tAge\tIncome\tScore\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << "\t"
             << d[i].age << "\t"
             << d[i].income << "\t"
             << d[i].score << endl;
    }
    obj.sum(d, n);
    obj.avg(d, n);
    return 0;
}













































