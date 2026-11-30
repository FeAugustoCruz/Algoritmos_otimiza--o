#define MAX_OBJ 500
#define MAX_MOC 50

#define PESO_CAP 10//-> alfa da FO como (FO = FO alfa*4)
#define PESO_DUP 100

typedef struct tSolucaoBIN{
    int mat_sol[MAX_MOC][MAX_OBJ];
    int fo;

}SolucaoBIN;

typedef struct tSolucao{
    int vet_pesos[MAX_MOC];
    int vet_sol[MAX_OBJ];
    int fo;

}Solucao;

int num_obj;
int num_moc;

int vet_val_obj[MAX_OBJ];
int vet_pes_obj[MAX_OBJ];
int vet_cap_moc[MAX_MOC];
//vetor de indice de objetos ordenados
int vet_ind_obj_ord[MAX_OBJ];

void simann(float alfa, int sa_max, float temp_ini, float temp_fin, Solucao& s, float tem_max);
void grasp(int lrc, float tem_max, Solucao& s, float& temp_exe, float &tem_mel,int& qtd_sol);

void heu_bl_rand(Solucao& s, const int iter);
void heu_bl_pm(Solucao&s);
void heu_bl_mm(Solucao &s);
void heu_bl_pm_nd(Solucao& s);

void gerar_vizinha(Solucao& s);
void heu_con_ale(Solucao& s);
void heu_con_gul(Solucao& s);
    //essa heuristica utiliza de um percentual de aleatoriedade para gerar outras soluções viáveis
    
void heu_con_ale_gul(Solucao& s, const int per_ale);
void ordenar_objetos();

void calcular_FO(Solucao& s);
void escrever_sol(Solucao& s);
void calcular_FOBIN(SolucaoBIN& s);
void escrever_solBIN(SolucaoBIN& s);//Sempre se for um parametro estático, deve ser por referência!
void testar_dados(char* arq);
void ler_dados(char* arq);
