#include <bits/stdc++.h>
#include <unistd.h>
using std::cin;
using std::cout;
using std::endl;
using std::string;
typedef long long ll;
const int B=5000,M=3;
const string color_red[2] = {"\033[0;31m","\033[0m"};
const string color_blue[2] = {"\033[0;34m","\033[0m"};
const string file_name[2] = {"tic_tac_toe0.data","tic_tac_toe1.data"};
const int buffer_time = 5e4; // mu'sec
string a[M];
string ID[3];
int game_round;
bool type;

namespace IO{
    std::fstream fin;
    std::fstream fout;
    template<typename T> void user_read(T &x){cin>>x;}
    template<typename T,typename...V> void user_read(T &x,V&...v){
        user_read(x);user_read(v...);
    }
    template<typename T> void user_write(T x){cout<<x<<std::flush;}
    template<typename T,typename...V> void user_write(T x,V...v){
        user_write(x);user_write(v...);
    }
    void user_clear(){assert(!system("clear"));}
    void user_input_clear(){
        cin.clear();
        cin.sync();
        string rubbish;
        std::getline(cin,rubbish);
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

string color_input(string s){
    for(int i=0;i<s.size();++i){
        if(s[i]=='O'){
            s.insert(i,color_red[0]);
            i+=color_red[0].size();
            s.insert(i+1,color_red[1]);
            i+=color_red[1].size();
        }else if(s[i]=='X'){
            s.insert(i,color_blue[0]);
            i+=color_blue[0].size();
            s.insert(i+1,color_blue[1]);
            i+=color_blue[1].size();
        }
    }   
    return s;
}
bool check_input(int x,int y){
    if(x<1 || x>3) return 0;
    if(y<1 || y>3) return 0;
    if(x!=-1 && y!=-1 && a[x-1][y-1]!='.') return 0;
    return 1;
}

void prepare(){
    IO::user_write("Player ID: ");
    IO::user_read(ID[0]);
    IO::user_clear();
    IO::file_read("playerID.data",ID[1]);
    if(!ID[1].size()){
        type=0;
        IO::file_write<string>("playerID.data",ID[0]+'\n');
    }else{
        type=1,swap(ID[0],ID[1]);
        IO::file_write<string>("playerID.data",ID[1]+'\n',1);
    }
    if(type){
        IO::file_write<string>(file_name[type],"0\n...\n...\n...");
    }
}

int check_end(){
    for(int i=0;i<3;++i){
        if(a[i][0]=='X' && a[i][1]=='X' && a[i][2]=='X') return 1;
        if(a[0][i]=='X' && a[1][i]=='X' && a[2][i]=='X') return 1;
        if(a[i][0]=='O' && a[i][1]=='O' && a[i][2]=='O') return 0;
        if(a[0][i]=='O' && a[1][i]=='O' && a[2][i]=='O') return 0;
    }
    if(a[0][0]=='X' && a[1][1]=='X' && a[2][2]=='X') return 1;
    if(a[0][0]=='O' && a[1][1]=='O' && a[2][2]=='O') return 0;
    if(game_round==9) return 2;
    return -1;
}

void update(){
    int timer=0;
    while(1){
        IO::fin.open(file_name[type^1],std::ios::in);
        IO::file_input(game_round);
        for(int i=0;i<3;++i) IO::file_input(a[i]);
        IO::fin.close();
        int is_win = check_end();
        if(is_win!=-1){
            IO::file_read<string,string>("playerID.data",ID[0],ID[1]);
            IO::user_clear();
            if(is_win==2) IO::user_write("Draw.\n");
            else if(is_win^type) IO::user_write(ID[type]+", You Lose.\n");
            else IO::user_write(ID[type]+", You Win.\n");
            usleep(buffer_time);
            system("./clear.sh");
            return;
        }
        
        auto show_info = [&](){
            IO::file_read<string,string>("playerID.data",ID[0],ID[1]);
            IO::user_clear();
            IO::user_write("Player: "+ID[0]+" "+ID[1]+'\n');
            IO::user_write(color_input(string("Your pieces is: ")+(type ? "X" : "O")+'\n'));
            for(int i=0;i<3;++i) if(a[i].size()) IO::user_write(color_input(a[i])+'\n');
        };

        if(game_round%2!=type){
            const int refresh_rate=20;
            if(timer%refresh_rate==0){
                show_info();
                IO::user_write(string("Waiting").append(timer/refresh_rate%6,'.')+'\n');
            }
        }else{
            show_info();
            int x,y;
            IO::user_write("It's your turn: ");
            while(IO::user_read<int,int>(x,y),
            !check_input(x,y) || cin.fail()){
                IO::user_write("Failed.\n");
                IO::user_input_clear();
                IO::user_write("It's your turn: ");
            }
            a[x-1][y-1]=type ? 'X' : 'O';
            ++game_round;
            IO::fout.open(file_name[type],std::ios::out);
            IO::file_output(game_round+'\n');
            for(int i=0;i<3;++i) IO::file_output(a[i]+'\n');
            IO::fout.close();
            IO::file_clear(file_name[type^1]);
        }
        ++timer;
        usleep(buffer_time);
    }
}

int main(){
    prepare();
    update();
    return 0;
}