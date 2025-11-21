#include <bits/stdc++.h>
using namespace std;

struct Item {
    int value;
    int weight;
    double ratio;   // value/weight
};

// Print current item list (debug)
void printItems(const vector<Item>& items) {
    cout << "\nItems (value, weight, ratio):\n";
    for (int i = 0; i < items.size(); i++) {
        cout << "  Item " << i+1 
             << ": v=" << items[i].value 
             << ", w=" << items[i].weight 
             << ", ratio=" << fixed << setprecision(2) << items[i].ratio << "\n";
    }
    cout << "\n";
}

double fractionalKnapsack(int W, vector<Item> items) {
    cout << "===============================\n";
    cout << " FRACTIONAL KNAPSACK (Greedy)\n";
    cout << "===============================\n\n";

    // compute ratio
    for (auto &it : items) {
        it.ratio = (double)it.value / it.weight;
    }

    cout << "Initial Items:\n";
    printItems(items);

    // sort by ratio descending
    sort(items.begin(), items.end(), 
        [](const Item &a, const Item &b) {
            return a.ratio > b.ratio;
        }
    );

    cout << "After Sorting by Ratio (v/w):\n";
    printItems(items);

    double totalValue = 0.0;

    cout << "Starting Capacity = " << W << "\n\n";

    for (int i = 0; i < items.size(); i++) {
        if (W == 0) {
            cout << "Knapsack is full. Stopping.\n";
            break;
        }

        cout << "--------------------------------------------\n";
        cout << "Considering Item " << i+1 << " (v=" << items[i].value 
             << ", w=" << items[i].weight 
             << ", ratio=" << items[i].ratio << ")\n";

        if (items[i].weight <= W) {
            // take full item
            cout << "Full item fits.\n";
            W -= items[i].weight;
            totalValue += items[i].value;

            cout << "  -> Taking FULL item.\n";
            cout << "     Remaining Capacity = " << W << "\n";
            cout << "     Total Value = " << totalValue << "\n";
        } 
        else {
            // take fractional part
            double fraction = (double)W / items[i].weight;
            double valueTaken = items[i].value * fraction;

            cout << "Item is too heavy.\n";
            cout << "  -> Taking FRACTION = " << fixed << setprecision(4) 
                 << fraction * 100 << "%\n";
            cout << "  -> Value added = " << valueTaken << "\n";

            totalValue += valueTaken;
            W = 0;

            cout << "Knapsack now FULL.\n";
            cout << "Total Value = " << totalValue << "\n";
        }
    }

    cout << "\n=====================================\n";
    cout << " FINAL MAXIMUM VALUE = " << totalValue << "\n";
    cout << "=====================================\n";

    return totalValue;
}

int main() {
    vector<Item> items = {
        {60, 10},
        {100, 20},
        {120, 30}
    };

    int W = 50;

    fractionalKnapsack(W, items);

    return 0;
}
