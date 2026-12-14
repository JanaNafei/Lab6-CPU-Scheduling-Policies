
#include <queue>
#include "scheduler.h"

vector<int> runSPN  (const vector<Process>& p, int last) { 
    int n = p.size();
    vector<int> timeline(last, -1);
    vector<int> rem(n);
    vector<bool> done(n, false);
    for(int i = 0; i < n; i++) { //initialize remaining time to service time for all processes
        rem[i] = p[i].serv_prior;
    }
    int current = -1;
    for(int i = 0; i < last; i ++){ //loop all time slots
        if(current == -1){  //only if cpu is free
            int best = -1; //the process that will be executed
            for(int j = 0; j < n; j++){ //loop all processes to find the best
                if(p[j].arrival <= i && !done[j]){ //if this process has already arrived and not done
                    if(best == -1 || p[j].serv_prior < p[best].serv_prior){ //if there's no best or this process st is less than the best
                        best = j;
                    }
                }
                
            }
            current = best;
        }
        //execute the process
        if(current != -1){
            timeline[i] = current;
            rem[current] -= 1;
            //check if the process has finished
            if(rem[current] == 0){
                done[current] = 1;
                current = -1;
            }
        }   
    } 
    return timeline;
}
vector<int> runHRRN (const vector<Process>& p, int last) { 
    int n = p.size();
    vector<int> timeline(last, -1);
    vector<int> rem(n);
    vector<bool> done(n, false);
    for(int i = 0; i < n; i++) {
        rem[i] = p[i].serv_prior;
    }
    int current = -1;
    for(int i = 0; i < last; i ++){
        if(current == -1){
            int best = -1;
            double best_ratio = -1;
            for(int j = 0; j < n; j++){
                if(p[j].arrival <= i && !done[j]){
                    int waiting = i - p[j].arrival;
                    double ratio = (double)(waiting + p[j].serv_prior)/p[j].serv_prior;
                    if(best_ratio == -1 || ratio > best_ratio){
                        best_ratio = ratio;
                        best = j;
                    }
                }
            }
            current = best;
        }
        if(current != -1){
            timeline[i] = current;
            rem[current] -= 1;
            //check if the process has finished
            if(rem[current] == 0){
                done[current] = 1;
                current = -1;
            }
        }   
    }
    return timeline ;
}

vector<int> runFB2i(const vector<Process>& p, int last) {

    int n = p.size();

    vector<int> timeline(last, -1);
    vector<int> rem(n);
    vector<int> level(n, 0);
    vector<int> quantumLeft(n, 0);

    // Initialize remaining service time
    for(int i = 0; i < n; i++) {
        rem[i] = p[i].serv_prior;
    }

    // Create the queues
    vector<queue<int>> queues(last + 2);

    int current = -1;

    for(int t = 0; t < last; t++) {

        // Add new arrivals to Q0
        for(int i = 0; i < n; i++) {
            if(p[i].arrival == t) {
                queues[0].push(i);
            }
        }

        // Check if a higher-priority queue has a process
        if(current != -1) {

            bool higherWaiting = false;

            for(int L = 0; L < level[current]; L++) {
                if(!queues[L].empty()) {
                    higherWaiting = true;
                    break;
                }
            }

            // Interrupt current process if needed
            if(higherWaiting) {
                queues[level[current]].push(current);
                current = -1;
            }
        }

        // Select from the highest-priority nonempty queue
        if(current == -1) {

            for(int L = 0; L < (int)queues.size(); L++) {

                if(!queues[L].empty()) {
                    current = queues[L].front();
                    queues[L].pop();
                    break;
                }
            }
        }

        // Execute current process
        if(current != -1) {

            // Give it a quantum if it doesn't have one
            if(quantumLeft[current] == 0) {
                quantumLeft[current] = 1 << level[current];
            }

            timeline[t] = current;

            rem[current]--;
            quantumLeft[current]--;

            // Check if process finished
            if(rem[current] == 0) {
                current = -1;
            }

            // Check if quantum finished
            else if(quantumLeft[current] == 0) {

                bool othersWaiting = false;

                for(int L = 0; L < (int)queues.size(); L++) {
                    if(!queues[L].empty()) {
                        othersWaiting = true;
                        break;
                    }
                }

                // Move down one level if others are waiting
                if(othersWaiting) {
                    level[current]++;
                }

                queues[level[current]].push(current);
                current = -1;
            }
        }
    }

    return timeline;
}

vector<int> runAging(const vector<Process>& p, int last, int q) {

    int n = p.size();

    vector<int> timeline(last, -1);
    vector<int> priority(n);

    vector<int> ready;
    vector<bool> added(n, false);

    // Initialize original priorities
    for(int i = 0; i < n; i++) {
        priority[i] = p[i].serv_prior;
    }

    int current = -1;

    // Schedule every q time units
    for(int t = 0; t < last; t += q) {

        // Add newly arrived processes
        for(int i = 0; i < n; i++) {

            if(!added[i] && p[i].arrival <= t) {
                ready.push_back(i);
                added[i] = true;
            }
        }

        // Reset current process to its original priority
        if(current != -1) {
            priority[current] = p[current].serv_prior;
        }

        // Increase priority of waiting processes
        for(int i = 0; i < (int)ready.size(); i++) {
            priority[ready[i]]++;
        }

        // Put previous process back into ready list
        if(current != -1) {
            ready.push_back(current);
            current = -1;
        }

        // Find the process with the highest priority
        int best = -1;

        for(int i = 0; i < (int)ready.size(); i++) {

            int id = ready[i];

            if(best == -1 || priority[id] > priority[ready[best]]) {
                best = i;
            }
        }

        // Select the process
        if(best != -1) {
            current = ready[best];
            ready.erase(ready.begin() + best);
        }

        // Run selected process for q time units
        for(int k = 0; k < q && t + k < last; k++) {

            if(current != -1) {
                timeline[t + k] = current;
            }
        }
    }

    return timeline;
}
