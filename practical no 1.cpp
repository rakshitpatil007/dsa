#include <iostream>
using namespace std;
class Attendance
{
    int total, attendance[50];
    int highest, lowest;
    int zeroCount = 0;
    int common, commonCount = 0;
public:
    void getdata()
Page 2 of 83
    {
        cout << "Enter the number of students:" << endl;
        cin >> total;
        for(int i = 0; i < total; i++)
        {
        }
            cout << "Enter the attendance of student " << i + 1 << ":" << endl;
            cin >> attendance[i];
            if(i == 0)
            {
            }
                highest = attendance[i];
                lowest = attendance[i];
            else
            {
            }
                if(attendance[i] > highest)
                    highest = attendance[i];
                if(attendance[i] < lowest)
                    lowest = attendance[i];
            if(attendance[i] == 0)
                zeroCount++;
        for(int i = 0; i < total; i++)
        {
Page 3 of 83
            int frequency = 0;
            for(int j = 0; j < total; j++)
            {
            }
                if(attendance[i] == attendance[j])
                    frequency++;
            if(frequency > commonCount)
            {
            }
        }
    }
                commonCount = frequency;
                common = attendance[i];
    void display()
    {
        int totalAttendance = 0;
        for(int i = 0; i < total; i++)
        {
        }
            totalAttendance += attendance[i];
        float average = (float)totalAttendance / total;
        cout << "Average attendance: " << average << endl;
Page 4 of 83
        cout << "Highest attendance: " << highest << endl;
        cout << "Lowest attendance: " << lowest << endl;
        cout << "Zero attendance: " << zeroCount << endl;
        cout << "Most common attendance: " << common << endl;
        cout << "Number of students having same attendance: "
             << commonCount << endl;
    }
};
int main()
{
}
    Attendance student;
    student.getdata();
    student.display();
    return 0
