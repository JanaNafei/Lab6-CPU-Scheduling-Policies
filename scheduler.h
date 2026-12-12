#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <string>
#include <vector>
using namespace std;
// serv_prior = service time for algorithms 1-7, initial priority for Aging (8)
struct Process { char name; int arrival; int serv_prior; };
// Prototypes for policies
// timeline[t] = index of the process running at slot t, or -1 if idle.
// Size is `last`.
vector<int> runFCFS (const vector<Process>& p, int last);
vector<int> runRR   (const vector<Process>& p, int last, int q);
vector<int> runSPN  (const vector<Process>& p, int last);
vector<int> runSRT  (const vector<Process>& p, int last);
vector<int> runHRRN (const vector<Process>& p, int last);
vector<int> runFB1  (const vector<Process>& p, int last);
vector<int> runFB2i (const vector<Process>& p, int last);
vector<int> runAging(const vector<Process>& p, int last, int q);
// timeline[t] = index of the process running at slot t, or -1 if idle.
void printTrace(const string& label, const vector<Process>& p,const vector<int>& timeline, int last);
void printStats(const string& label, const vector<Process>& p,const vector<int>& timeline);
#endif
