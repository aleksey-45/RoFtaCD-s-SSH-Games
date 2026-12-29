#include <bits/stdc++.h>
#include <unistd.h>
using std::cin;
using std::cout;
using std::endl;
using std::string;
const int B=5000,SIZE=19,WIN=1;
const string color_Red[2] = {"\033[0;31m","\033[0m"};
const string color_Blue[2] = {"\033[0;34m","\033[0m"};
const string color_Black[2] = {"\033[0;30m","\033[0m"};
const string file_name[3] = {"wuziqi0.data","wuziqi1.data","wuziqi_show.data"};
const int buffer_time = 5e4; // mu'sec
string a[SIZE];
std::vector<string> ID;
string room_path,playerID;
int room_ID;
int game_round,lastX=-1,lastY=-1;
int type; // 0: player0, 1: player1, 2: audience

void system(string s){
    char c[s.size() + 1];
    strcpy(c,s.c_str());
    system(c);
}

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
        x<1 || x>ROOM_LIMIT || cin.fail()){
            IO::user_write("Invalid room ID.\n");
            IO::user_input_clear();
            IO::user_write("Input your room ID: ");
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
        read_ID_file(room_path,players);
        bool o=1;
        if(!players.empty()) for(string s:players) if(s==name) o=0;
        if(o) players.push_back(name);
        IO::user_clear();
        write_ID_file(room_path,players);
        return {players,name};
    }

}

string color_input(string s){
    for(int i=0;i<s.size();++i){
        if(s[i]=='O' || s[i]=='o'){
            s.insert(i,color_Red[0]);
            i+=color_Red[0].size();
            s.insert(i+1,color_Red[1]);
            i+=color_Red[1].size();
        }else if(s[i]=='X' || s[i]=='x'){
            s.insert(i,color_Blue[0]);
            i+=color_Blue[0].size();
            s.insert(i+1,color_Blue[1]);
            i+=color_Blue[1].size();
        }else if(s[i]=='-'){
            // s.insert(i,color_Black[0]);
            // i+=color_Black[0].size();
            // s.insert(i+1,color_Black[1]);
            // i+=color_Black[1].size();
        }
    }   
    return s;
}
bool check_input(int x,char y){
    y=std::toupper(y);
    if(x<1 || x>SIZE) return 0;
    if(y<'A' || y>'A'+SIZE-1) return 0;
    y=y-'A'+1;
    if(x!=-1 && y!=-1 && a[y-1][x-1]!='-') return 0;
    return 1;
}
void output_board(){
    string axis_X="  ",row,axis_Y;
    for(int i=1;i<=SIZE;++i){
        if(i<10) axis_X+=' ',axis_X+=i+'0',axis_X+=' ';
        else axis_X+=' ',axis_X+=(i/10)+'0',axis_X+=(i%10)+'0';
    }
    axis_X+='\n';
    IO::user_write(axis_X);
    for(int i=0;i<SIZE;++i){
        axis_Y+=('A'+i),axis_Y+=' ';
        for(int j=0;j<SIZE;++j) row+=' ',row+=a[i][j],row+=' ';
        row+='\n';
        IO::user_write(axis_Y+color_input(row));
        row.clear();
        axis_Y.clear();
    }
}

void prepare(){
    room_path=string("room")+std::to_string(room_ID=Room::get_user_room_input())+"/";
    if(!Room::dir_exists(room_path)) Room::create_room(room_path);
    auto [ID,playerID] = Room::get_users_ID(room_path);
    if(ID.size()>0 && playerID==ID[0]) type=0;
    else if(ID.size()>1 && playerID==ID[1]) type=1;
    else type=2;
    if(type==0){
        system(string("./clear.sh ")+room_path);
        Room::write_ID_file(room_path,ID);
    }
    if(type==1){
        IO::file_write<string>(room_path+file_name[type],"0\n-1 -1\n");
    }
    for(int i=0;i<SIZE;++i) a[i].resize(SIZE,'-');
    output_board();
}

int check_end(){
    auto is_same = [&](int o,int x,int y,char c)->bool {
        if(o==0){
            if(x+WIN-1>=SIZE) return 0;
            for(int i=0;i<WIN;++i) if(a[y][x+i]!=c) return 0;
            return 1;
        }else if(o==1){
            if(y+WIN-1>=SIZE) return 0;
            for(int i=0;i<WIN;++i) if(a[y+i][x]!=c) return 0;
            return 1;
        }else if(o==2){
            if(y+WIN-1>=SIZE || x+WIN-1>=SIZE) return 0;
            for(int i=0;i<WIN;++i) if(a[y+i][x+i]!=c) return 0;
            return 1;
        }else{
            if(y-WIN+1<0 || x+WIN-1>=SIZE) return 0;
            for(int i=0;i<WIN;++i) if(a[y-i][x+i]!=c) return 0;
            return 1;
        }
    };
    for(int i=0;i<SIZE;++i) for(int j=0;j<SIZE;++j) for(int k=0;k<4;++k){
        if(is_same(k,i,j,'O')) return 0;
        if(is_same(k,i,j,'X')) return 1;
    }
    if(game_round==SIZE*SIZE) return 2;
    return -1;
}

void update(){
    int timer=0,sx=-1,sy=-1;
    while(1){
        IO::fin.open(room_path+file_name[type^1],std::ios::in);
        IO::file_input(game_round);
        IO::file_input<int,int>(lastX,lastY);
        IO::fin.close();
        if(lastX!=-1 && lastY!=-1) a[lastY-1][lastX-1] = type ? 'O' : 'X';
        int is_win = check_end();
        if(is_win!=-1){
            Room::read_ID_file(room_path,ID);
            IO::user_clear();
            output_board();
            if(is_win==2) IO::user_write("Draw.\n");
            else if(is_win^type) IO::user_write(ID[type]+", You Lose.\n");
            else IO::user_write(ID[type]+", You Win.\n");

            IO::file_write<string>(room_path+file_name[2],"0\n");
            for(int i=0;i<SIZE;++i){
                IO::file_write<string>(room_path+file_name[2],a[i]+'\n',1);
            }
            if(is_win==2) IO::file_write<string>(room_path+file_name[2],"Draw.\n",1);
            else{
                IO::file_write<string>(room_path+file_name[2],ID[is_win]+" Win, "+ID[is_win^1]+" Lose.\n",1);
            }

            usleep(buffer_time*21);
            system(string("./clear.sh ")+room_path);
            return;
        }
        
        auto show_info = [&](){
            Room::read_ID_file(room_path,ID);
            IO::user_clear();
            IO::user_write("Players: \033[0;31m"+ID[0]+" \033[0;34m"+ID[1]+"\033[0m\n");
            IO::user_write("Audiences: ");
            for(int i=2;i<ID.size();++i) IO::user_write(ID[i]+' ');
            IO::user_write("\n");
            IO::user_write(string("Your pieces is: ")+color_input(type ? "X" : "O")+'\n');
            IO::file_write<string>(room_path+file_name[2],"1\n");
            for(int i=0;i<SIZE;++i){
                IO::file_write<string>(room_path+file_name[2],a[i]+'\n',1);
            }
            output_board();
        };

        if(game_round%2!=type){
            const int refresh_rate=20;
            if(timer%refresh_rate==0){
                if(sx!=-1 && sy!=-1) a[sy-1][sx-1] = !type ? 'o' : 'x';
                show_info();
                IO::user_write(string("Waiting").append(timer/refresh_rate%6,'.')+'\n');
                if(sx!=-1 && sy!=-1) a[sy-1][sx-1] = !type ? 'O' : 'X';
            }
        }else{
            if(lastX!=-1 && lastY!=-1) a[lastY-1][lastX-1] = type ? 'o' : 'x';
            show_info();
            int x;char y;
            IO::user_write("It's your turn: ");
            while(IO::user_read<int,char>(x,y),
            !check_input(x,y) || cin.fail()){
                IO::user_write("Failed.\n");
                IO::user_input_clear();
                IO::user_write("It's your turn: ");
            }
            y=std::toupper(y)-'A'+1;
            a[y-1][x-1]=type ? 'X' : 'O';
            if(lastX!=-1 && lastY!=-1) a[lastY-1][lastX-1] = type ? 'O' : 'X';
            ++game_round;
            sx=x,sy=y;
            IO::fout.open(room_path+file_name[type],std::ios::out);
            IO::file_output<int,char>(game_round,'\n');
            IO::file_output<int,char,int,char>(x,' ',y,'\n');
            IO::fout.close();
            IO::file_clear(room_path+file_name[type^1]);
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
            int sit;
            Room::read_ID_file(room_path,ID);
            IO::fin.open(room_path+file_name[2],std::ios::in);
            IO::file_input(sit);
            if(sit==0){
                string s1,s2,s3,s4;
                for(int i=0;i<SIZE;++i) IO::file_input(a[i]);
                IO::file_input<string,string,string,string>(s1,s2,s3,s4);
                output_board();
                IO::user_write(s1+" "+s2+" "+s3+" "+s4+'\n');
                return;
            }else{
                for(int i=0;i<SIZE;++i) IO::file_input(a[i]);
            }
            IO::fin.close();

            IO::user_write("Players: \033[0;31m"+ID[0]+" \033[0;34m"+ID[1]+"\033[0m\n");
            IO::user_write("Audiences: ");
            for(int i=2;i<ID.size();++i) IO::user_write(ID[i]+' ');
            IO::user_write("\n");
            output_board();
        }
        ++timer;
        usleep(buffer_time);
    }
}

int main(){
    prepare();
    if(type!=2) update();
    else watching();
    return 0;
}