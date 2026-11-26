#include<bits/stdc++.h>
#include <xlnt/xlnt.hpp>

using namespace std;
using namespace xlnt;

#define USE_EXCEL 1 

#define all(a) a.begin(), a.end()
#define rall(a) a.rbegin(), a.rend()
typedef long long ll;
typedef long double ld;

ll min_support_frac = 60;  // percentage
ld min_confidence = 80;
ll NumTransactions, min_support;
bool canMerge=1;

vector<string> Data;
map<char, set<ll>> vertical;
vector<map<set<char>,set<ll>>> frequent;
//vector< pair< pair<set<char>,set<char>> , pair<ld,ld> > > all_rules;
vector<tuple<set<char>,set<char>,ld,ld>> all_rules;

set<char> merge_itemset(set<char> x, set<char> y){
    set<char> merged;
    for(auto c:x) merged.insert(c);
    for(auto c:y) merged.insert(c);
    if(merged.size()!=x.size()+1) canMerge=0;
    return merged;
}

set<ll> merge_TiD(set<ll> x, set<ll> y){
    set<ll> merged;
    for(auto c1:x){
        /*for(auto c2:y){
            if(c1==c2) merged.insert(c1);
        }*/
        if (y.count(c1)>0) merged.insert(c1);
    }
    return merged;
}

ll mul_ceil(ll x, ll y){
    ll ans = (x*y+99)/100;
    return ans;
}

ld get_support(set<char> s){
    ll sz = s.size();
    return frequent[sz-1][s].size();
}


void pre_excel() {
  workbook wb;
  wb.load("../data/Horizontal_Format.xlsx");
  auto ws = wb.active_sheet();

  for (auto r : ws.rows(false)) {
    string s;
    for (auto c : r) {
      s += c.to_string();
    }
    Data.push_back(s);
  }
  NumTransactions = Data.size()-1;
  min_support = mul_ceil(min_support_frac, NumTransactions);
}

void pre(){
    freopen("../data/Horizontal_Format.csv", "r", stdin);
    string s;
    while(getline(cin, s)){
        Data.push_back(s);
    }
    NumTransactions = Data.size()-1;
    min_support = mul_ceil(min_support_frac, NumTransactions);
}

void to_vertical(){
    for(ll i=1;i<Data.size();++i){
        //ll cur_id = Data[i][0]-'0';
        ll cur_id=0;
        ll ind=0;
        while (Data[i][ind]>='0' && Data[i][ind]<='9') {
            cur_id*=10;
            cur_id+=(Data[i][ind]-'0');
            ind++;
        }
        for(ll j=ind;j<Data[i].size();++j){
            if(Data[i][j]==',' || Data[i][j]=='"') continue;
            vertical[Data[i][j]].insert(cur_id);
        }
    }
}

void get_frequent_itemsets(){
    map<set<char>, set<ll>> cur_lvl;
    for(auto[Item,Ids]:vertical){
        /*set<char> tmp;
        tmp.insert(x);*/
        if(Ids.size()>=min_support) cur_lvl[{Item}] = Ids;
    }
    while(!cur_lvl.empty()){
        frequent.push_back(cur_lvl);
        map<set<char>, set<ll>> nxt_lvl;
        for(auto [First_ItemSet,First_Ids]:frequent.back()){
            for(auto [Second_ItemSet,Second_Ids]:frequent.back()){
                set<char> Merged_ItemSets = merge_itemset(First_ItemSet,Second_ItemSet);
                set<ll> Merged_TransactionsIds = merge_TiD(First_Ids,Second_Ids);
                if(canMerge && Merged_TransactionsIds.size()>=min_support) nxt_lvl[Merged_ItemSets]=Merged_TransactionsIds;
                canMerge=1;
            }
        }
        cur_lvl=nxt_lvl;
    }
}

void get_rules(){
    for(ll i=1;i<frequent.size();++i){
        for(auto[ItemSet,Ids]:frequent[i]){
            for(ll mask=1 ; mask<((1<<(i+1))-1) ; ++mask){
                set<char> s1,s2;
                ll pos=0;
                for(auto c:ItemSet){
                    if(mask&(1<<pos)) s1.insert(c);
                    else s2.insert(c);
                    pos++;
                }
                ld confidence = (ld)Ids.size()*100 / get_support(s1);
                ld lift = (ld)Ids.size() * NumTransactions / (ld)(get_support(s1)*get_support(s2));
                all_rules.push_back({s1,s2 ,confidence, lift});
            }
        }
    }
}

void print_frequent_itemsets(){
    cout<<endl<<"Printing the frequent itemsets......"<<endl<<endl;
    for(ll i=0;i<frequent.size();++i){
        auto lvl = frequent[i];
        cout<<"L"<<i+1<<": "<<endl;
        for(auto [ItemSet,Ids]:lvl){
            cout<<"{";
            ll la=0;
            for(auto c:ItemSet){
                if(la) cout<<", ";
                cout<<c;
                la=1;
            }
            cout<<"} : ";
            cout<<"{";
            la=0;
            for(auto c:Ids){
                if(la) cout<<", ";
                cout<<c;
                la=1;
            }
            cout<<"}"<<endl;
        }
        cout<<endl;
    }
}

void print_all_rules(){
    cout<<endl<<"Printing all the rules......"<<endl<<endl;
    ll cnt = 1;
    for(auto [x1,x2,conf,lift]:all_rules){
        ll la=0;
        cout<<"Rule #"<<cnt<<":"<<endl;
        for(auto c:x1){
            if(la) cout<<", ";
            cout<<c;
            la=1;
        }
        cout<<" --> ";
        la=0;
        for(auto c:x2){
            if(la) cout<<", ";
            cout<<c;
            la=1;
        }
        cout<<endl;
        cout<<"lift: "<<lift<<endl;
        cout<<endl;
        cnt++;
    }
}

void print_strong_rules(){
    cout<<endl<<"Printing the strong rules......"<<endl<<endl;
    ll cnt=1;
    for(auto [x1,x2,conf,lift]:all_rules){
        if(conf<min_confidence) continue;
        ll la=0;
        cout<<"Rule #"<<cnt<<":"<<endl;
        for(auto c:x1){
            if(la) cout<<", ";
            cout<<c;
            la=1;
        }
        cout<<" --> ";
        la=0;
        for(auto c:x2){
            if(la) cout<<", ";
            cout<<c;
            la=1;
        }
        cout<<endl;
        cout<<"confidence: "<<conf<<"%"<<endl;
        cout<<"lift: "<<lift<<endl;
        cout<<endl;
        cnt++;
    }
}

int main(){
    //test("in.txt", "out.txt");
    ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    
    #if USE_EXCEL
    pre_excel();
    #else
    pre();
    #endif
    to_vertical();
    get_frequent_itemsets();
    get_rules();
    print_frequent_itemsets();
    print_all_rules();
    print_strong_rules();

}

