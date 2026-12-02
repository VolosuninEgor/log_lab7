#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <stack>
#include <chrono>

size_t S = 10;

void print_matrix(const std::vector<std::vector<int>>& matrix){
    std::cout<<std::setw(3)<<' ';
    for(size_t i=0;i<matrix.size();++i){std::cout<<std::setw(3)<<i+1;}
    for(size_t i=0;i<matrix.size();++i){
        std::cout<<'\n'<<std::setw(3)<<i+1;
        for(size_t j=0;j<matrix[i].size();++j){
            std::cout<<std::setw(3)<<matrix[i][j];
        }
    }
    std::cout<<"\n";
}

void print_list(const std::vector<std::vector<size_t>>& list_s){
    for(size_t i=0;i<list_s.size();++i){
        std::cout<<i+1<<":";
        for(size_t j=0;j<list_s[i].size();++j){
            std::cout<<' '<<list_s[i][j]+1;
        }
        std::cout<<'\n';
    }
}

// 1.1
std::vector<std::vector<int>> gen_matrix_s(std::mt19937& gen){
    std::uniform_int_distribution<int> distrib_size(2,S);
    int n=distrib_size(gen);
    std::vector<std::vector<int>> matrix(n,std::vector<int>(n,0));
    std::uniform_int_distribution<int> distrib_edge(0,1);

    for(size_t i=0;i<matrix.size();++i){
        for(size_t j=i+1;j<matrix.size();++j){
            int value=distrib_edge(gen);
            matrix[i][j]=value;
            matrix[j][i]=value;
        }
    }
    return matrix;
}

std::vector<std::vector<size_t>> gen_list_s(
    const std::vector<std::vector<int>>& matrix_s){
    size_t n=matrix_s.size();
    std::vector<std::vector<size_t>> list_s(n);

    for(size_t i=0;i<n;++i){
        for(size_t j=0;j<n;++j){
            if(matrix_s[i][j]==1)list_s[i].push_back(j);
        }
    }
    return list_s;
}

// 1.2
void dfs_matrix_rec(const std::vector<std::vector<int>>& matrix_s,
                    size_t v,std::vector<bool>& num){
    num[v]=true;
    std::cout<<v+1<<' ';
    for(size_t i=0;i<matrix_s.size();++i){
        if(matrix_s[v][i]==1 && !num[i]){
            dfs_matrix_rec(matrix_s,i,num);
        }
    }
}

void pog_matrix_rec(const std::vector<std::vector<int>>& matrix_s){
    std::vector<bool> num(matrix_s.size(),false);
    for(size_t v=0;v<matrix_s.size();++v){
        if(!num[v]){
            dfs_matrix_rec(matrix_s,v,num);
            std::cout<<"\n";
        }
    }
    std::cout<<'\n';
}

// 1.3
void dfs_list_rec(const std::vector<std::vector<size_t>>& list_s,
                  size_t v,std::vector<bool>& num){
    num[v]=true;
    std::cout<<v+1<<' ';
    for(size_t i=0;i<list_s[v].size();++i){
        size_t to=list_s[v][i];
        if(!num[to])dfs_list_rec(list_s,to,num);
    }
}

void pog_list_rec(const std::vector<std::vector<size_t>>& list_s){
    std::vector<bool> num(list_s.size(),false);
    for(size_t v=0;v<list_s.size();++v){
        if(!num[v]){
            dfs_list_rec(list_s,v,num);
            std::cout<<"\n";
        }
    }
    std::cout<<'\n';
}

// 2.1
void dfs_matrix_iter(const std::vector<std::vector<int>>& matrix_s,
                     size_t start,std::vector<bool>& num){
    std::stack<size_t> st;
    st.push(start);

    while(!st.empty()){
        size_t v=st.top();
        st.pop();
        if(num[v])continue;

        num[v]=true;
        std::cout<<v+1<<' ';

        for(size_t i=matrix_s.size();i-->0;){
            if(matrix_s[v][i]==1 && !num[i]){
                st.push(i);
            }
        }
    }
}

void pog_matrix_iter(const std::vector<std::vector<int>>& matrix_s){
    std::vector<bool> num(matrix_s.size(),false);
    for(size_t v=0;v<matrix_s.size();++v){
        if(!num[v]){
            dfs_matrix_iter(matrix_s,v,num);
            std::cout<<"\n";
        }
    }
    std::cout<<'\n';
}

// доп по спискам
void dfs_list_iter(const std::vector<std::vector<size_t>>& list_s,
                   size_t start,std::vector<bool>& num){
    std::stack<size_t> st;
    st.push(start);

    while(!st.empty()){
        size_t v=st.top();
        st.pop();
        if(num[v])continue;

        num[v]=true;
        std::cout<<v+1<<' ';

        for(size_t i=list_s[v].size();i-->0;){
            size_t to=list_s[v][i];
            if(!num[to])st.push(to);
        }
    }
}

void pog_list_iter(const std::vector<std::vector<size_t>>& list_s){
    std::vector<bool> num(list_s.size(),false);
    for(size_t v=0;v<list_s.size();++v){
        if(!num[v]){
            dfs_list_iter(list_s,v,num);
            std::cout<<"\n";
        }
    }
    std::cout<<'\n';
}

int main(){
    std::random_device rd;
    std::mt19937 gen(rd());

    std::vector<std::vector<int>> matrix_s=gen_matrix_s(gen);
    std::vector<std::vector<size_t>> list_s=gen_list_s(matrix_s);

    std::cout<<"КОЛИЧЕСТВО ВЕРШИН: "<<matrix_s.size()<<'\n';
    std::cout<<"\nМАТРИЦА СМЕЖНОСТИ:\n";
    print_matrix(matrix_s);

    std::cout<<"\nСПИСКИ СМЕЖНОСТИ:\n";
    print_list(list_s);

    std::cout<<"\nОБХОД В ГЛУБИНУ (МАТРИЦА, РЕКУРСИЯ):\n";
    auto t1=std::chrono::steady_clock::now();
    pog_matrix_rec(matrix_s);
    auto t2=std::chrono::steady_clock::now();
    std::cout<<"ВРЕМЯ: "
             <<std::chrono::duration_cast<std::chrono::nanoseconds>(t2-t1).count()
             <<" нс\n";

    std::cout<<"\nОБХОД В ГЛУБИНУ (СПИСКИ, РЕКУРСИЯ):\n";
    t1=std::chrono::steady_clock::now();
    pog_list_rec(list_s);
    t2=std::chrono::steady_clock::now();
    std::cout<<"ВРЕМЯ: "
             <<std::chrono::duration_cast<std::chrono::nanoseconds>(t2-t1).count()
             <<" нс\n";

    std::cout<<"\nОБХОД В ГЛУБИНУ (МАТРИЦА, БЕЗ РЕКУРСИИ):\n";
    t1=std::chrono::steady_clock::now();
    pog_matrix_iter(matrix_s);
    t2=std::chrono::steady_clock::now();
    std::cout<<"ВРЕМЯ: "
             <<std::chrono::duration_cast<std::chrono::nanoseconds>(t2-t1).count()
             <<" нс\n";

    std::cout<<"\nОБХОД В ГЛУБИНУ (СПИСКИ, БЕЗ РЕКУРСИИ):\n";
    t1=std::chrono::steady_clock::now();
    pog_list_iter(list_s);
    t2=std::chrono::steady_clock::now();
    std::cout<<"ВРЕМЯ: "
             <<std::chrono::duration_cast<std::chrono::nanoseconds>(t2-t1).count()
             <<" нс\n";

    return 0;
}
