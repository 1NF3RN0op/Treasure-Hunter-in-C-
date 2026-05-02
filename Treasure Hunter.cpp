#include <iostream>
using namespace std;

struct Item
{
    float profit;
    float weight;
    float ratio;
};

int main()
{
    int n;
    float w;
    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter knapsack capacity: ";
    cin >> w;

    Item items[100];
    float fraction[100]={0};

    cout << "Enter profit and weight for each item:\n";

    for (int i=0; i<n; i++)
    {
        cin >> items[i].profit >> items[i].weight;
        items[i].ratio=items[i].profit/items[i].weight;
    }

    for (int i=0; i<n-1; i++)
    {
        for (int j=0; j<n-i-1; j++)
        {
            if (items[j].ratio<items[j+1].ratio)
            {
                Item temp=items[j];
                items[j]=items[j + 1];
                items[j+1]=temp;
            }
        }
    }
    float totalProfit=0;
    for (int i=0; i<n && w>0; i++)
    {
        if (items[i].weight<=w)
        {
            fraction[i]=1.0f;
            totalProfit+=items[i].profit;
            w-=items[i].weight;
        }
        else
        {
            fraction[i]=w/items[i].weight;
            totalProfit+=items[i].profit*fraction[i];
            w=0;
        }
    }
    totalProfit=(int)(totalProfit*100+0.5f)/100.0f;
    cout << "\nMaximum Total Profit: " << totalProfit << endl;
    cout << "Fractions taken (in sorted order): ";
    for (int i=0; i<n; i++)
    {
        float f=(int)(fraction[i]*100+0.5f)/100.0f;
        cout << f;

        if (i!=n-1)
        {
            cout << " ";
        }
    }
    cout << endl;
    return 0;
}
