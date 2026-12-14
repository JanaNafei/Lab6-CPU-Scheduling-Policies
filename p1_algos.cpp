# include <queue>
#include "scheduler.h"

// FCFS -> First Come First Served
vector<int> runFCFS(const vector<Process>& p, int last){    
    vector<int> timeline(last, -1); // -1 = idle
    int t = 0;                               
    for (int i = 0; i < (int)p.size(); i++) {
        if (t < p[i].arrival) t = p[i].arrival; // CPU idles until it arrives
        for (int k = 0; k < p[i].serv_prior && t < last; k++)
            timeline[t++] = i; // run i for its whole service time
    }
    return timeline;
}

// RR -> Round Robin
vector<int> runRR  (const vector<Process>& p, int last, int q){ int n = p.size();
vector<int> timeline(last, -1);
vector<int> rem(n);  // remaining service time of each process
for (int i = 0; i < n; i++) rem[i] = p[i].serv_prior;
queue<int> ready;  // ready queue (process indices)
int next = 0; // next process that has not arrived yet
int cur = -1; // process on the CPU 
int used = 0;// slots of its quantum the current process used
    for (int t = 0; t < last; t++){
        while (next < n && p[next].arrival <= t) ready.push(next++);
        // current process leaves the CPU if it finished or used its quantum, if unfinished it goes to the back
        if (cur != -1 && (rem[cur] == 0 || used == q)){
            if (rem[cur] > 0) ready.push(cur);
            cur = -1;
        }
        // if the CPU is free,take the process at the front of the queue
        if (cur == -1 && !ready.empty()){
            cur = ready.front();
            ready.pop();
            used = 0;
        }
        if (cur != -1){
            timeline[t] = cur;
            rem[cur]--;
            used++;
        }
    }
    return timeline;
}

// SRT -> Shortest REmaining time
vector<int> runSRT (const vector<Process>& p, int last){  
 int n = p.size();
 vector<int> timeline(last, -1);
 vector<int> rem(n);                 
for (int i = 0; i < n; i++) rem[i] = p[i].serv_prior;
for (int t = 0; t < last; t++){
        // finding the process with the shortest remaining time that has arrived and is not finished
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= t && rem[i] > 0 && (best == -1 || rem[i] < rem[best]))
                best = i;                    
}
        if (best != -1) {                  
            timeline[t] = best;
            rem[best]--;
}
    }
    return timeline;
}
// FB1 -> Feedback with 1 quantum
vector<int> runFB1 (const vector<Process>& p, int last){ int n = p.size();
    vector<int> timeline(last, -1);
    vector<int> rem(n), lvl(n, 0);// lvl is current queue level of each process
    for (int i = 0; i < n; i++) rem[i] = p[i].serv_prior;
    vector<queue<int> > qs(last + 2); // qs[0] = highest priority
    int next = 0; 
    int cur = -1;
    for (int t = 0; t < last; t++) {
        while (next < n && p[next].arrival <= t) { lvl[next] = 0; qs[0].push(next++); }
        // the process that just ran goes back: one level down if anyone else is waiting, otherwise it stays on its level
        if (cur != -1){
            if (rem[cur] > 0) {
                bool othersWaiting = false;
                for (size_t L = 0; L < qs.size(); L++)
                    if (!qs[L].empty()) othersWaiting = true;
                if (othersWaiting) lvl[cur]++;
                qs[lvl[cur]].push(cur);
    }
            cur = -1;
}
        // pick the front process of the highest-priority non-empty queue
        for (size_t L = 0; L < qs.size(); L++) {
            if (!qs[L].empty()) { cur = qs[L].front(); qs[L].pop(); break; }
        }
        if (cur != -1) { timeline[t] = cur; rem[cur]--; }
}
    return timeline;
}