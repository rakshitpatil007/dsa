#include<iostream>
using namespace std;
class Patient
{
    int n, id[50], searchID;
public:
    void getdata()
    {
        cout<<"Enter number of patients: ";
        cin>>n;
        cout<<"Enter patient IDs in ascending order:"<<endl;
        for(int i=0; i<n; i++)
            cin>>id[i];
        cout<<"Enter patient ID to search: ";
        cin>>searchID;
    }
    void linearSearch()
    {
        int found=0;
        for(int i=0; i<n; i++)
        {
            if(id[i]==searchID)
            {
                found=1;
                cout<<"Patient ID found at location "<<i+1<<" using Linear Search."<<endl;
                break;
            }
        }
        if(found==0)
            cout<<"Patient ID not found."<<endl;
    }
    void binarySearch()
    {
        int low=0, high=n-1, mid;
        int found=0;
        while(low<=high)
        {
            mid=(low+high)/2;
            if(id[mid]==searchID)
            {
                found=1;
                cout<<"Patient ID found at location "<<mid+1<<" using Binary Search."<<endl;
                break;
            }
            else if(searchID<id[mid])
                high=mid-1;
            else
                low=mid+1;
        }
        if(found==0)
            cout<<"Patient ID not found."<<endl;
    }
};
int main()
{
    Patient p;
    int choice;
    p.getdata();
    cout<<endl;
    cout<<"1. Linear Search"<<endl;
    cout<<"2. Binary Search"<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;
    switch(choice)
    {
        case 1:
            p.linearSearch();
            break;
        case 2:
            p.binarySearch();
            break;
        default:
            cout<<"Invalid choice."<<endl;
    }
    return 0;
}
