#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Proceso {
    int pid, llegada, servicio, inicio, fin, tiempoRestante;
    bool iniciado;
    Proceso(int p, int l, int s) : pid(p), llegada(l), servicio(s),
        inicio(-1), fin(-1), tiempoRestante(s), iniciado(false) {}
    int respuesta() const { return inicio - llegada; }
    int espera() const { return fin - llegada - servicio; }
    int retorno() const { return fin - llegada; }
};

class Simulador {
    vector<Proceso> base;
public:
    void cargar(const vector<Proceso>& v){ base=v; }

    void mostrar(const vector<Proceso>& v){
        cout<<"\nPID | Lleg | Serv | Ini | Fin | Resp | Esp | Ret\n";
        double sr=0,se=0,srto=0; 
        int maxf=0;
        for(auto&p:v){
            cout<<setw(3)<<p.pid<<" | "<<setw(4)<<p.llegada<<" | "<<setw(4)<<p.servicio
                <<" | "<<setw(3)<<p.inicio<<" | "<<setw(3)<<p.fin<<" | "
                <<setw(4)<<p.respuesta()<<" | "<<setw(3)<<p.espera()<<" | "<<setw(3)<<p.retorno()<<"\n";
            sr+=p.respuesta(); 
            se+=p.espera(); 
            srto+=p.retorno(); 
            if(p.fin>maxf) maxf=p.fin;
        }
        int n=v.size();
        cout<<"Prom resp="<<sr/n<<" espera="<<se/n<<" retorno="<<srto/n
            <<" throughput="<<(double)n/maxf<<"\n";
    }

    void FCFS(){
        vector<Proceso> v = base;
        sort(v.begin(),v.end(),[](Proceso&a,Proceso&b){return a.llegada<b.llegada;});
        int t=0; 
        for(auto& p:v){ 
            if(t<p.llegada) t=p.llegada; 
            p.inicio=t; 
            t+=p.servicio; 
            p.fin=t; 
        }
        cout<<"\n=== FCFS ==="; 
        mostrar(v);
    }

    void SPN(){
        vector<Proceso> v = base;
        vector<Proceso> ejec;
        int t=0;
        while(ejec.size()<v.size()){
            vector<Proceso> cola;
            for(auto&p:v){
                bool yaEjecutado = false;
                for(auto&q:ejec) if(q.pid==p.pid) yaEjecutado=true;
                if(p.llegada<=t && !yaEjecutado) cola.push_back(p);
            }
            if(cola.empty()){ t++; continue; }
            sort(cola.begin(),cola.end(),[](Proceso&a,Proceso&b){return a.servicio<b.servicio;});
            Proceso p=cola[0];
            if(t<p.llegada) t=p.llegada;
            p.inicio=t;
            t+=p.servicio;
            p.fin=t;
            ejec.push_back(p);
        }
        cout<<"\n=== SPN ==="; 
        mostrar(ejec);
    }

    void RR(int q){
        vector<Proceso> v = base; 
        int n=v.size(),t=0,fin=0; 
        queue<int> cola;
        vector<bool> en(n,false);
        while(fin<n){
            for(int i=0;i<n;i++) 
                if(v[i].llegada<=t && v[i].tiempoRestante>0 && !en[i]){
                    cola.push(i); en[i]=true;
                }
            if(cola.empty()){ t++; continue; }
            int i=cola.front(); cola.pop(); en[i]=false;
            if(!v[i].iniciado){ v[i].inicio=t; v[i].iniciado=true; }
            int usar=min(q,v[i].tiempoRestante); 
            t+=usar; 
            v[i].tiempoRestante-=usar;
            if(v[i].tiempoRestante==0){ v[i].fin=t; fin++; }
            else{ cola.push(i); en[i]=true; }
        }
        cout<<"\n=== Round Robin ==="; 
        mostrar(v);
    }
};

int main(){
    int n; 
    cout<<"Cantidad de procesos: "; 
    cin>>n;
    vector<Proceso> v;
    for(int i=0;i<n;i++){
        int id,l,s;
        cout<<"PID Llegada Servicio: "; 
        cin>>id>>l>>s;
        v.push_back(Proceso(id,l,s));
    }
    Simulador sim; 
    sim.cargar(v);
    int op;
    do{
        cout<<"\n1.FCFS  2.SPN  3.RoundRobin  4.Salir\nOpcion: "; 
        cin>>op;
        if(op==1) sim.FCFS(); 
        else if(op==2) sim.SPN(); 
        else if(op==3){
            int q;
            cout<<"Quantum: "; 
            cin>>q; 
            sim.RR(q);
        }
    }while(op!=4);
}



