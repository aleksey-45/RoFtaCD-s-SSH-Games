#include <bits/stdc++.h>
#include <unistd.h>
using std::string;
const int B=5000,SIZE=54,SIZE_LORD=20,SIZE_FARMER=(SIZE-SIZE_LORD)/2;
const string file_name[4] = {"pocker3_0.data","pocker3_1.data","pocker3_2.data","pocker3_show.data"};
const int buffer_time = 5e4; // mu'sec
std::vector<string> ID;
string room_path,playerID;
int room_ID;
int game_round;
int type; // 0: player0, 1: player1, 2: player2, 3: audience

void system(string s){
    char c[s.size() + 1];
    strcpy(c,s.c_str());
    system(c);
}
string toupper(string s){
    for(char &x:s) if(isalpha(x)) x=std::toupper(x);
    return s;
}

namespace IO{
    std::ifstream fin;
    std::ofstream fout;
    template<typename T> void user_read(T &x){std::cin>>x;}
    template<typename T,typename...V> void user_read(T &x,V&...v){
        user_read(x);user_read(v...);
    }
    template<typename T> void user_write(T x){std::cout<<x<<std::flush;}
    template<typename T,typename...V> void user_write(T x,V...v){
        user_write(x);user_write(v...);
    }
    void set_user_write_style(int tp=0){
        std::cout<<(string("\033[")+std::to_string(tp)+'m');
    }
    void user_clear(){assert(!system("clear"));}
    void user_input_clear(){
        std::cin.clear();
        //std::cin.sync();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }

    template<typename T> void file_input(T &x){fin>>x;}
    template<typename T,typename...V> void file_input(T &x,V&...v){
        file_input(x);file_input(v...);
    }
    template<typename...V> void file_read(string file_name,V &...v){
        fin.open(file_name,std::ios::in);
        file_input(v...);
        fin.close();
    }
    template<typename T> void file_output(T x){fout<<x<<std::flush;}
    template<typename T,typename...V> void file_output(T x,V...v){
        file_output(x);file_output(v...);
    }
    template<typename...V> void file_write(string file_name,V ...v,bool o=0){
        fout.open(file_name,o ? std::ios::app : std::ios::out);
        file_output(v...);
        fout.close();
    }
    void file_clear(string s){fout.open(s,std::ios::out | std::ios::trunc);fout.close();}
}

namespace Room{
    const int ROOM_LIMIT=20;
    bool dir_exists(string path){
        std::filesystem::path dir_path = path;
        return std::filesystem::exists(dir_path) && std::filesystem::is_directory(dir_path);
    }
    void create_room(string room_path){
        std::filesystem::create_directory(room_path);
        system(string("./clear.sh ")+room_path);
    }

    int get_user_room_input(){
        IO::user_clear();
        IO::user_write("Input your room ID: ");
        int x=-1;
        while(IO::user_read<int>(x),
        x<1 || x>ROOM_LIMIT || std::cin.fail()){
            IO::user_write("Invalid room ID.\n");
            IO::user_write("Input your room ID: ");
            IO::user_input_clear();
        }
        IO::user_clear();
        IO::user_write("Connected.\n");
        return x;
    }

    void read_ID_file(string room_path,std::vector<string> &players){
        int cnt;
        players.clear();
        IO::fin.open(room_path+"playerID.data",std::ios::in);
        IO::file_input(cnt);
        if(cnt!=0){
            players.resize(cnt);
            for(int i=0;i<cnt;++i) IO::file_input(players[i]);
        }
        IO::fin.close();
    }

    void write_ID_file(string room_path,const std::vector<string> &players){
        if(players.empty()) return;
        IO::fout.open(room_path+"playerID.data",std::ios::out);
        IO::file_output<int,char>(players.size(),'\n');
        for(string x:players){
            IO::file_output(x+'\n');
        }
        IO::fout.close();
    }

    std::pair<std::vector<string>,string> get_users_ID(string room_path){
        std::vector<string> players;
        string name;
        IO::user_write("Input your player ID: ");
        IO::user_read(name);
        IO::user_input_clear();
        read_ID_file(room_path,players);
        bool o=1;
        if(!players.empty()) for(string s:players) if(s==name) o=0;
        if(o) players.push_back(name);
        IO::user_clear();
        write_ID_file(room_path,players);
        return {players,name};
    }

}

//           0    1   2   3    4    5      6    7     8     9     10     11    12    13    14   15
enum DeckID{NONE,ONE,TWO,THR,THRP1,THRP2,TWOM3,THRM2,STR,PLANE1,PLANE2,FOURP2,FOURP4,FOUR,KING,WRONG};
struct Cards{
    int num,col;
    bool operator<(const Cards &A)const{
        if (num>13||A.num>13) return num<A.num;
        if (num>2&&A.num>2||num<3&&A.num<3) return num<A.num;
        return A.num<3;  
    }
};
struct Deck{ // players play this set of cards in a round
    std::vector<Cards> vc;
    DeckID id;
};
namespace Poker{
    int next_card[]={0,2,14,4,5,6,7,8,9,10,11,12,13,1,15,-1};
    int cmp(int x,int y){ // compare two DeckID;
        if (x==y) return -1;
        if (x>12||y>12) return x<y;
        return 0;
    }
    bool operator<(const Deck &A,const Deck &B){
        if (A.id==NONE) return 1;
        int p=cmp(A.id,B.id); if (p!=-1) return p;
        return A.vc[0]<B.vc[0];
    }
    Deck to_deck(std::vector<Cards> &A){
        if (A.size()==0) return {{},NONE};
        auto chk=[&](int l,int r)->bool {
            for (int i=l;i<r;i++) if (A[i].num!=A[i+1].num) return 0;
            return 1; 
        };
        auto trans=[&](int p=0)->void {
            std::map<Cards,std::vector<Cards>> mp;
            std::vector<Cards> tmp;
            for (auto [x,y]:A) mp[{x,0}].push_back({x,y});
            std::vector<Cards>().swap(A);
            for (auto &[x,vec]:mp) if (vec.size()>2){
                if (p) for (int i=0;i<3;i++) A.push_back(vec.back()),vec.pop_back();
                else for (auto it:vec) A.push_back(it);
            }
            for (auto [x,vec]:mp) if (vec.size()<=2) for (auto it:vec) A.push_back(it); 
        };
        trans();
        if (A.size()==1) return {A,ONE};
        if (A.size()==2){
            if (A[0].num==14&&A[1].num==15) return {A,KING};
            if (chk(0,1)) return {A,TWO};
        }
        if (A.size()==3){ if (chk(0,2)) return {A,THR};}
        if (A.size()==4){
            if (chk(0,3)) return {A,FOUR};
            if (chk(0,2)) return {A,THRP1};
        }
        if (A.size()==5){if (chk(0,2)) return {A,THRP2};}
        if (A.size()==6){if (chk(0,3)) return {A,FOURP2};}
        if (A.size()==7){
            trans(1);
            if (chk(0,2)&&chk(3,5)&&next_card[A[0].num]==A[3].num) return {A,PLANE1};
        }
        if (A.size()==8){
            trans(1);
            if (chk(0,2)&&chk(3,5)&&next_card[A[0].num]==A[3].num) return {A,PLANE2};
            trans();
            if (chk(0,3)&&chk(4,5)&&chk(6,7)) return {A,FOURP4};
        }
        if (A.size()>=5){
            int f=0;
            for (int i=0;i+1<A.size();i++) f|=next_card[A[i].num]!=A[i+1].num;
            if (!f) return {A,STR};
        }
        if (A.size()>=6){
            int f=0;
            if (A.size()%2==0){
                for (int i=0;i<A.size();i+=2) f|=i+2<A.size()&&next_card[A[i].num]!=A[i+2].num||!chk(i,i+1);
                if (!f) return {A,TWOM3}; 
            }
            if (A.size()%3==0){
                f=0;
                for (int i=0;i<A.size();i+=3) f|=i+3<A.size()&&next_card[A[i].num]!=A[i+3].num||!chk(i,i+2);
                if (!f) return {A,THRM2};
            }
        }
        return {{},WRONG};
    }
    bool is_subset(std::vector<Cards> &A,std::vector<Cards> &B){
        std::vector<int> cnt(16,0);
        for(auto [x,y]:B) cnt[x]++; for(auto [x,y]:A) cnt[x]--;
        for(int i=1;i<16;i++) if(cnt[i]<0) return 0;
        return 1;
    }
    std::mt19937 rnd(time(0));
    void shuffle_machine(std::vector<Cards> &res){
        std::vector<Cards>().swap(res);
        for (int i=1;i<=13;i++) for (int j=1;j<=4;j++) res.push_back({i,j});
        res.push_back({14,0}),res.push_back({15,0});
        std::shuffle(res.begin(),res.end(),rnd);   
    }
}
using namespace Poker;
namespace PokerIO{
    int poker_file_read(string path,std::vector<Cards> &vec){
        int tmp=-1;
        vec.clear();int cnt;
        IO::fin.open(path,std::ios::in);
        IO::file_input(cnt);
        vec.resize(cnt);
        for(int i=0;i<cnt;++i) IO::file_input<int,int>(vec[i].num,vec[i].col);
        IO::file_input(tmp);
        IO::fin.close();
        return tmp;
    }
    void poker_file_write(string path,const std::vector<Cards> &vec){
        IO::fout.open(path,std::ios::out);
        IO::file_output<int,char>(vec.size(),'\n');
        for(auto [num,col]:vec) IO::file_output<int,char,int,char>(num,' ',col,'\n');
        IO::fout.close();
    }
    int get_poker_size(string path){
        int x;
        IO::file_read<int>(path,x);
        return x;
    }
    std::vector<string> table = {"","A","2","3","4","5","6","7","8","9","10","J","Q","K","joker","JOKER"};
    //int suit_color[5] = {1,34,31,33,32};// poker suit: spade heart club dianmond
    int suit_color[5] = {1,0,0,0,0};
    void poker_user_write(const std::vector<Cards> &vec){
        IO::user_write("( ");
        for(auto [num,col]:vec){
            IO::set_user_write_style(suit_color[col]);
            IO::user_write(table[num]+" ");
            IO::set_user_write_style();
        }
        IO::user_write(")\n");
    }

    int check_input(string s,std::vector<Cards> &res){
        //std::cerr<<"<<"<<s<<'\n';
        res.clear();
        std::vector<string> vec;
        string tmp;
        for(char c:s){
            if(isdigit(c)||isalpha(c)) tmp+=c;
            else if(tmp.size()) vec.push_back(tmp),tmp.clear();
        }
        if(tmp.size()) vec.push_back(tmp);
        if(!vec.size()) return 0;
        if(vec.size()==1 && vec[0]=="0" || toupper(vec[0])=="PASS" || toupper(vec[0])=="CHECK") return 1;
        for(string x:vec){
            bool flag=0;
            for(int i=1;i<table.size();++i){
                if(table[i]==x){
                    flag=1;
                    res.push_back({i,0});
                    break;
                }
            }
            if(!flag) return 0;
        }
        return 1;
    }

    void poker_user_read(std::vector<Cards> &vec){
        string s;
        IO::user_write("Input your deck: ");
        while(std::getline(std::cin,s),!check_input(s,vec) || std::cin.fail()){
            if(s.size()) IO::user_write("Illgeal input.\n");
            IO::user_write("Input your deck: ");
        }
    }
}
using namespace PokerIO;

void prepare(){
    room_path=string("room")+std::to_string(room_ID=Room::get_user_room_input())+"/";
    if(!Room::dir_exists(room_path)) Room::create_room(room_path);
    auto x = Room::get_users_ID(room_path);
    ID=x.first,playerID=x.second;

    if(ID.size()>0 && playerID==ID[0]) type=0;
    else if(ID.size()>1 && playerID==ID[1]) type=1;
    else if(ID.size()>2 && playerID==ID[2]) type=2;
    else type=3;
    if(type==0){
        system(string("./clear.sh ")+room_path);
        Room::write_ID_file(room_path,ID);
        std::vector<Cards> heap;
        shuffle_machine(heap);
        poker_file_write(room_path+"card_heap.data",heap);
    }
    if(type<=2){
        std::vector<Cards> heap,tmp;
        poker_file_read(room_path+"card_heap.data",heap);
        if(type==0) for(int i=0;i<SIZE_LORD;++i) tmp.push_back(heap[i]);
        else{
            for(int i=SIZE_LORD+(type-1)*SIZE_FARMER;i<SIZE_LORD+type*SIZE_FARMER;++i) tmp.push_back(heap[i]);
        }
        std::sort(tmp.begin(),tmp.end());
        poker_file_write(room_path+file_name[type],tmp);
    }
}

int check_end(){
    if(ID.size()<3) return -1;
    if(get_poker_size(room_path+file_name[0])==0) return 0;
    if(get_poker_size(room_path+file_name[1])==0) return 1;
    if(get_poker_size(room_path+file_name[2])==0) return 1;
    return -1;
}

void update(){
    auto show_info = [&](){
        Room::read_ID_file(room_path,ID);
        IO::user_clear();
        IO::user_write("Players:");
        for(int i=0;i<std::min(3,(int)ID.size());++i){
            if(i==0) IO::set_user_write_style(34);
            else IO::set_user_write_style(31);
            IO::set_user_write_style(1);
            IO::user_write(string(" ")+ID[i]+"["+std::to_string(get_poker_size(room_path+file_name[i]))+"]");
        }
        IO::set_user_write_style();
        IO::user_write("\n");

        IO::user_write("Audiences: ");
        IO::set_user_write_style(1);
        for(int i=3;i<ID.size();++i) IO::user_write(ID[i]+' ');
        IO::set_user_write_style();
        IO::user_write("\n");
        IO::user_write("Last deck: ");
        if(ID.size()<3 || game_round==-1) IO::user_write("None\n");
        else{
            int max_deck_round;
            std::vector<Cards> vec;
            max_deck_round=poker_file_read(room_path+"desktop.data",vec);
            IO::set_user_write_style(max_deck_round%3 ? 31 : 34);
            IO::set_user_write_style(1);
            IO::user_write(ID[max_deck_round%3]);
            IO::set_user_write_style();
            poker_user_write(vec);
        }
        IO::user_write("\n");
        // your hand
        std::vector<Cards> vec;
        poker_file_read(room_path+file_name[type],vec);
        IO::set_user_write_style(type ? 31 : 34);
        IO::set_user_write_style(1);
        IO::user_write(playerID);
        IO::user_write(string("[")+std::to_string(get_poker_size(room_path+file_name[type]))+"]");
        IO::set_user_write_style();
        IO::user_write(": ");
        poker_user_write(vec);
        IO::user_write("\n");
    };
    int timer=0;
    while(1){
        int is_win=check_end();
        if(is_win!=-1){
            IO::user_clear();
            if(is_win==0){
                IO::user_write((string)ID[0]+" Win.\n");
                IO::user_write((string)ID[1]+" and "+ID[2]+" Lose.\n");
            }else{
                IO::user_write((string)ID[1]+" and "+ID[2]+" Win.\n");
                IO::user_write((string)ID[0]+" Lose.\n");
            }
            system(string("./clear.sh ")+room_path);
            return;
        }
        IO::file_read<int>(room_path+"game_round.data",game_round);
        if((game_round+1)%3!=type || ID.size()<3){
            const int refresh_rate=20;
            if(timer%refresh_rate==0){
                show_info();
                IO::user_write(string("Waiting").append(timer/refresh_rate%6,'.')+'\n');
            }
        }else{
            show_info();
            IO::user_write("It's your turn.\n");
            ++game_round;
            int max_deck_round;
            std::vector<Cards> cur,all,last_tmp;
            Deck tmp,last;
            max_deck_round=poker_file_read(room_path+"desktop.data",last_tmp);
            last=to_deck(last_tmp);
            poker_file_read(room_path+file_name[type],all);
            while(1){
                poker_user_read(cur);
                if(is_subset(cur,all) && (tmp=to_deck(cur)).id!=WRONG){
                    if(game_round==0 && tmp.id==NONE) continue;
                    if(max_deck_round%3!=game_round%3 && tmp.id==NONE) break;
                    if(max_deck_round%3==game_round%3 && tmp.id!=NONE) break;
                    if(max_deck_round%3!=game_round%3 && last<tmp) break;
                }
                IO::user_write("your deck is not allowed.\n");
                cur.clear();
            }

            if(tmp.id!=NONE){ 
                std::vector<bool> ban(all.size(),0);
                std::vector<Cards> new_all;
                for(Cards &y:cur) for(int i=0;i<all.size();i++) if(!ban[i])
                    if(y.num==all[i].num){y.col=all[i].col,ban[i]=1; break;}
                for(int i=0;i<all.size();i++) if(!ban[i]) new_all.push_back(all[i]);
                std::swap(all,new_all);
                poker_file_write(room_path+file_name[type],all);
                poker_file_write(room_path+"desktop.data",cur);
                IO::file_write<int>(room_path+"desktop.data",game_round,1);
            }
            IO::file_write<int>(room_path+"game_round.data",game_round);
        }
        ++timer;
        usleep(buffer_time);
    }
}

void watching(){
    int timer=0;
    while(1){
        const int refresh_rate=20;
        if(timer%refresh_rate==0){
            IO::user_clear();
            Room::read_ID_file(room_path,ID);
            IO::user_clear();
            IO::user_write("Players:");
            for(int i=0;i<std::min(3,(int)ID.size());++i){
                if(i==0) IO::set_user_write_style(34);
                else IO::set_user_write_style(31);
                IO::set_user_write_style(1);
                IO::user_write(string(" ")+ID[i]+"["+std::to_string(get_poker_size(room_path+file_name[i]))+"]");
            }
            IO::set_user_write_style();
            IO::user_write("\n");

            IO::user_write("Audiences: ");
            IO::set_user_write_style(1);
            for(int i=3;i<ID.size();++i) IO::user_write(ID[i]+' ');
            IO::set_user_write_style();
            IO::user_write("\n");
            IO::user_write("Last deck: ");
            if(ID.size()<3 || game_round==0) IO::user_write("None\n\n");
            else{
                int max_deck_round;
                std::vector<Cards> vec;
                max_deck_round=poker_file_read(room_path+"desktop.data",vec);
                IO::set_user_write_style(max_deck_round%3 ? 31 : 34);
                IO::set_user_write_style(1);
                IO::user_write(ID[max_deck_round%3]);
                IO::set_user_write_style();
                poker_user_write(vec);
            }
            if(game_round>=0) IO::user_write(string("It's ")+ID[game_round%3]+"'s turn.\n\n");

            // players' situation
            for(int i=0;i<3;++i){
                std::vector<Cards> vec;
                poker_file_read(room_path+file_name[i],vec);
                IO::set_user_write_style(i ? 31 : 34);
                IO::set_user_write_style(1);
                IO::user_write(ID[i]);
                IO::user_write(string("[")+std::to_string(get_poker_size(room_path+file_name[i]))+"]");
                IO::set_user_write_style();
                IO::user_write(": ");
                poker_user_write(vec);
                IO::user_write("\n");
            }         
        }
        ++timer;
        usleep(buffer_time);
    }
}

int main(){
    prepare();
    if(type!=3) update();
    else watching();
    return 0;
}