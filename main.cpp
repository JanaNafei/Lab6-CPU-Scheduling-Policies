#include <iostream>
#include <cstdio>
#include <queue>
#include "scheduler.h"

// helper functions
string readLine() {
    string s;
    getline(cin, s);
   // strips '\r' in case a hidden test that uses Windows line endings.
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}
vector<string> split(const string& s, char d) {
    vector<string> out;
    string item = "";                 
    for (char c : s) {                
        if (c == d) {   // hit a separator: the item is finished
            out.push_back(item);
            item = "";  // start a new empty item
        } else {
            item += c; // normal character: add it to the item
        }
    }
    out.push_back(item); // the last item has no separator after it
    return out;
}

// Printers
void printTrace(const string& label, const vector<Process>& p,const vector<int>& timeline, int last){
     int n = p.size();
    bool aging = (label == "Aging");   // Aging: serv_prior is a priority, so processes never finish
    printf("%-6s", label.c_str());
    for (int t = 0; t <= last; t++) printf("%d ", t % 10);
    printf("\n");

    for (int i = 0; i < 2 * last + 8; i++) printf("-");
    printf("\n");
    // one row per process
    for (int i = 0; i < n; i++) {
        printf("%-6c", p[i].name);
        int executed = 0;                       
        for (int t = 0; t < last; t++) {
            char c = ' ';
            if (timeline[t] == i) {
                c = '*';       // running now
                executed++;
            } else if (t >= p[i].arrival && (aging || executed < p[i].serv_prior)) {
                c = '.';  // arrived, not finished, not running: ready
            }
            printf("|%c", c);
        }
        printf("| \n");
    }
    for (int i = 0; i < 2 * last + 8; i++) printf("-");
    printf("\n\n");
}

// Prints the statistics table (finish, turnaround, normalized turnaround, means).
void printStats(const string& label, const vector<Process>& p,const vector<int>& timeline){
    int n = p.size();

    //for aging only: no service time
     if (label == "Aging") {
        printf("%s\n", label.c_str());

        printf("Process    |");
        for (int i = 0; i < n; i++) printf("  %c  |", p[i].name);

        printf("\nArrival    |");
        for (int i = 0; i < n; i++) printf("%3d  |", p[i].arrival);

        printf("\nPriority   |");
        for (int i = 0; i < n; i++) printf("%3d  |", p[i].serv_prior);

        printf("\nExecuted   |");
        vector<int> executed(n, 0);

    // finish time = (last slot the process ran) + 1
    vector<int> finish(n, 0);
    for (int t = 0; t < (int)timeline.size(); t++)
        if (timeline[t] >= 0) finish[timeline[t]] = t + 1;
    printf("%s\n", label.c_str());
    printf("Process    |");
    for (int i = 0; i < n; i++) printf("  %c  |", p[i].name);

    printf("\n");
    printf("Arrival    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].arrival);

    printf("\n");
    printf("Service    |");
    for (int i = 0; i < n; i++) printf("%3d  |", p[i].serv_prior);

    printf(" Mean|\n");
    printf("Finish     |");
    for (int i = 0; i < n; i++) printf("%3d  |", finish[i]);

    printf("-----|\n");
    double sumTurn = 0, sumNorm = 0;
    printf("Turnaround |");
    for (int i = 0; i < n; i++) {
        int turn = finish[i] - p[i].arrival;
        sumTurn += turn;
        printf("%3d  |", turn);
}
    printf("%5.2f|\n", sumTurn / n);
    printf("NormTurn   |");
    for (int i = 0; i < n; i++){
        double norm = (double)(finish[i] - p[i].arrival) / p[i].serv_prior;
        sumNorm += norm;
        printf("%5.2f|", norm);
}
    printf("%5.2f|\n", sumNorm / n);
    printf("\n");   // blank line after every block
}
}

// main : parser + dispatcher
int main(){
    string mode= readLine();        // "trace" or "stats"
    string policyLine= readLine();     // e.g. "1,2-4,3"
    int last= stoi(readLine());  // number of time slots to simulate
    int n= stoi(readLine()); // number of processes
    vector<Process> procs;
    for (int i = 0; i < n; i++) {
        vector<string> f= split(readLine(), ',');  // "B,2,6" -> {"B","2","6"}
        Process p;
        p.name= f[0][0];
        p.arrival= stoi(f[1]);
        p.serv_prior= stoi(f[2]);
        procs.push_back(p);
}
    for (const string& item: split(policyLine, ',')){
        vector<string> parts= split(item, '-');     // "2-4" -> {"2","4"}
        int id= stoi(parts[0]);
        int q= parts.size() > 1 ? stoi(parts[1]) : 1;
        string label;
        vector<int> tl;
        switch (id) {
            case 1: label = "FCFS";  tl = runFCFS(procs, last); break;
            case 2: label = "RR-" + to_string(q); tl = runRR(procs, last, q); break;
            case 3: label = "SPN";   tl = runSPN(procs, last); break;
            case 4: label = "SRT";   tl = runSRT(procs, last); break;
            case 5: label = "HRRN";  tl = runHRRN(procs, last); break;
            case 6: label = "FB-1";  tl = runFB1(procs, last); break;
            case 7: label = "FB-2i"; tl = runFB2i(procs, last); break;
            case 8: label = "Aging"; tl = runAging(procs, last, q); break;
            default: continue;
        }
        if (mode== "trace") printTrace(label, procs, tl, last);
        else                 printStats(label, procs, tl);
    }
    return 0;
}
