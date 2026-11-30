#include <stdio.h>
#include <string.h>
#include <memory.h>
#include "pmm.h"
#include <time.h>
#include <stdlib.h>

#define MAX(X, Y) ((X > Y) ? X : Y)//condição ternária (mais rápida de ser execultada)

int main(void){
    srand(time(NULL));


    char arq[50];
    strcpy(arq, "pmm1.txt");
    ler_dados(arq);

    /*ordenar_objetos();
    for(int j = 0; j < num_obj; j ++){
        printf("%d ", vet_ind_obj_ord[j]);
    }
    clock_t h;
    double tempoA, tempoG, tempoAG;
    Solucao solA, solG, solAG;
    h = clock();

    heu_con_ale(solA);
    tempoA = ((double)(clock() - h)) / CLOCKS_PER_SEC;
    heu_con_gul(solG);
    tempoG = ((double)(clock() - h)) / CLOCKS_PER_SEC;
    heu_con_ale_gul(solAG, 5);
    tempoAG = ((double)(clock() - h)) / CLOCKS_PER_SEC;


    calcular_FO(solA);
    calcular_FO(solG);
    calcular_FO(solAG);
    


    printf("FOA: %d\t tempo %.5f\n", solA.fo, tempoA);
    printf("FOG: %d\t tempo %.5f\n", solG.fo, tempoG);
    printf("FOAG: %d\t tempo %.5f\n", solAG.fo, tempoAG);
    escrever_sol(solA);
    strcpy(arq, "");
    testar_dados(arq);

    SolucaoBIN solB;
    memset(&solB, 0, sizeof(SolucaoBIN));//Vai zerar a matriz inteira! função conhecida como (zero-biting)
    solB.mat_sol[0][0] = 1;
    solB.mat_sol[0][1] = 1;
    solB.mat_sol[1][0] = 1;
    solB.mat_sol[1][2] = 1;

    clock_t h1;
    h1 = clock();
    for (int r = 0; r < 100; r++){
        calcular_FOBIN(solB);
    }

    double tempo1 = ((double)(clock() - h1)) / CLOCKS_PER_SEC;
    printf("FO %d\tTempo: %.5f\n", solB.fo, tempo1);
    escrever_solBIN(solB);
    printf("\n");

    Solucao sol;
    sol.vet_sol[0] = 0;
    sol.vet_sol[1] = 0;
    sol.vet_sol[2] = 1;
    sol.vet_sol[3] = -1;

    clock_t h;
    h = clock();
    for (int r = 0; r < 100; r++){
        calcular_FO(sol);
    }

    double tempo = ((double)(clock() - h)) / CLOCKS_PER_SEC;
    printf("FO %d\tTempo: %.5f\n", sol.fo, tempo);

    //escrever_sol(sol);
    

    Solucao sol, viz;
    heu_con_ale(sol);
    calcular_FO(sol);
    memcpy(&viz, &sol, sizeof(Solucao));
    gerar_vizinha(viz);
    calcular_FO(viz);
    escrever_sol(sol);
    escrever_sol(viz);
    Solucao spm, smm, sra;
    heu_con_ale(sra);
    calcular_FO(sra);
    memcpy(&spm, &sra, sizeof(Solucao));
    memcpy(&smm, &sra, sizeof(Solucao));
    printf("\n\nRD: %d\tMM: %d\tPM: %d\t\n", sra.fo, smm.fo, spm.fo);
    heu_bl_rand(sra, 3 * num_obj * num_moc);*/

    ordenar_objetos();

    Solucao sol;
    heu_con_ale(sol);
    calcular_FO(sol);
    //Não pode ser negativo!
    simann(0.975, num_obj * num_moc, sol.fo, 0.01, sol, 10);
    printf("FO: %d", sol.fo);

    grasp(10,10,sol,tem_exe, tem_mel, qtd_sol);

    return 0;
}

void simann(float alfa, int sa_max, float temp_ini, float temp_fin, Solucao& s, float tem_exe)
{
    Solucao s_atual, s_viz;

    memcpy(&s_atual, &s, sizeof(Solucao));

    double temp = temp_ini;

    while (temp > temp_fin)
    {
        for (int i = 0; i < sa_max; i++)
        {
            memcpy(&s_atual, &s, sizeof(Solucao));
            gerar_vizinha(s_viz);
            calcular_FO(s_viz);
            //Invertido pois é maximização
            double delta = s_atual.fo - s_viz.fo;
            if (delta < 0)
            {
                memcpy(&s_atual, &s_viz, sizeof(Solucao));
                //Invertido pois é maximização
                if (s_viz.fo > s.fo)        
                {
                    memcpy(&s, &s_viz, sizeof(Solucao));
                }else{
                    
                }
                
            }
            
        }
        temp = temp * alfa;
        float tempo = ((double)(clock() - h)  / CLOCKS_PER_SEC);
        
    }
    
}

void grasp(int lrc, float tem_max, Solucao& s, float& temp_exe, float &tem_mel,int& qtd_sol)
{

}

void heu_bl_rand(Solucao& s, const int iter)
{
    Solucao s_aux;
    INICIO : ;
    for (int i = 0; i < iter; i++)
    {
        memcpy(&s_aux, &s, sizeof(Solucao));
        gerar_vizinha(s_aux);
        calcular_FO(s_aux);
        if (s_aux.fo > s.fo)
        {
            memcpy(&s, &s_aux, sizeof(Solucao));
            goto INICIO;
        }
    }
}

void heu_bl_mm(Solucao& s)
{
    int mel_fo, mel_obj, mel_moc;
    mel_fo = s.fo;
    while (1)
    {
        int flag = 0;
        for (int j = 0; j < num_obj; j++)
        {
            int moc_ori = s.vet_sol[j];
            int fo_ori = s.fo;
            for (int i = -1; i < num_moc; i++)
            {
                if (moc_ori != i)
                {
                    s.vet_sol[j] = i;
                    calcular_FO(s);
                    if (s.fo > mel_fo)
                    {
                        mel_fo = s.fo;
                        mel_obj = j;
                        mel_moc = i;
                        flag = 1;
                    }
                }
            }
            s.vet_sol[j] = moc_ori;
            s.fo = fo_ori;
        }
        if (flag)
        {
            s.vet_sol[mel_obj] = mel_moc;
            s.fo = mel_fo;
        }
        else
            break;
    }
}

void heu_bl_pm(Solucao& s)
{
    INICIO : ;
    int mel_fo = s.fo;
    for (int j = 0; j < num_obj; j++)
    {
        int moc_ori = s.vet_sol[j];
        int fo_ori = s.fo;
        for (int i = -1; i < num_moc; i++)
        {
            if (moc_ori != i)
            {
                s.vet_sol[j] = i;
                calcular_FO(s);
                if (s.fo > mel_fo)
                    goto INICIO;
            }
        }
        s.vet_sol[j] = moc_ori;
        s.fo = fo_ori;
    }
}

void heu_bl_pm_nd(Solucao& s)
{
    int vet_aux[MAX_OBJ];
    for (int j = 0; j < num_obj; j++)
        vet_aux[j] = j;

    INICIO : ;
    int mel_fo = s.fo;
    for (int j = 0; j < num_obj; j++)
    {
        int pos = j + rand() % (num_obj - j);
        int obj = vet_aux[pos];

        int moc_ori = s.vet_sol[obj];
        int fo_ori = s.fo;
        for (int i = -1; i < num_moc; i++)
        {
            if (moc_ori != i)
            {
                s.vet_sol[obj] = i;
                calcular_FO(s);
                if (s.fo > mel_fo)
                    goto INICIO;
            }
        }
        s.vet_sol[obj] = moc_ori;
        s.fo = fo_ori;

        int aux = vet_aux[j];
        vet_aux[j] = vet_aux[pos];
        vet_aux[pos] = aux;
    }
}

void gerar_vizinha(Solucao& s){//Escolhe um objeto e troque ele de mochila
    int obj = rand() % num_obj;
    int moc;
    do
    {
        moc = rand() % (num_moc + 1) - 1;
    } while (moc == s.vet_sol[obj]);//enqunto ela foir igual a posição anterior!
    
    s.vet_sol[obj] = moc;

}

void ordenar_objetos(){
    for(int j = 0; j < num_obj; j ++){
        vet_ind_obj_ord[j] = j;
    }
    int flag = 1;
    //bouble shot
    while (flag)
    {
        flag = 0;
        for(int j = 0; j < num_obj - 1; j++){
            //casting par aevitar erro de divisão inteira!
            if((double)vet_val_obj[vet_ind_obj_ord[j]]/vet_pes_obj[vet_ind_obj_ord[j]] < (double)vet_val_obj[vet_ind_obj_ord[j + 1]]/ vet_pes_obj[vet_ind_obj_ord[j + 1]] ){//->? não entendi!
                int aux = vet_ind_obj_ord[j];
                vet_ind_obj_ord[j] = vet_ind_obj_ord[j + 1];
                vet_ind_obj_ord[j + 1] = aux;
                flag = 1;
            }
        }
    }
    
}

//Escolhendo valores aleatórios para uma solução possivel
void heu_con_ale(Solucao& s){
    for (int j = 0; j < num_obj; j ++){
        s.vet_sol[j] = rand() % (num_moc + 1) - 1;
    }
}
//Usa o conceito de valor peso para gerar uma solução viável
void heu_con_gul(Solucao& s){
    memset(&s.vet_pesos, 0, sizeof(s.vet_pesos));
    memset(&s.vet_sol, -1, sizeof(s.vet_sol));
    for(int j = 0; j < num_obj; j++){
        int obj = vet_ind_obj_ord[j];// obj -> indice ordenado 
        for(int i = 0; i < num_moc; i++){
            if(vet_pes_obj[obj] + s.vet_pesos[i] <= vet_cap_moc[i]){//tem que caber na capacidade ne KKKKK
                s.vet_sol[obj] = i;
                s.vet_pesos[i] += vet_pes_obj[obj];
                break;//-> evita que o mesmo objeto esntre em duas mochinas diferentes!
            }
        }
    }
}

void heu_con_ale_gul(Solucao& s, const int per_ale){
    int vet_aux[MAX_OBJ];
    memcpy(&vet_aux, &vet_ind_obj_ord, sizeof(vet_ind_obj_ord));
    //Obter a quantidade de objeto.
    int qtde = MAX(1, (per_ale/ 100.0) * num_obj);

    //Embaralhando o vetor aqui!
    for(int i = 0; i < qtde; i++){
        int pos = i + rand() % (num_obj - i);
        int aux = vet_aux[i];
        vet_aux[i] = vet_aux[pos];
        vet_aux[pos] = aux;


    }
    //Parte do código da gulosa 
    memset(&s.vet_pesos, 0, sizeof(s.vet_pesos));
    memset(&s.vet_sol, -1, sizeof(s.vet_sol));
    for(int j = 0; j < num_obj; j++){
        //Troquei o vetor ordenado pelo embaralhado
        int obj = vet_aux[j];
        for(int i = 0; i < num_moc; i++){
            if(vet_pes_obj[obj] + s.vet_pesos[i] <= vet_cap_moc[i]){
                s.vet_sol[obj] = i;
                s.vet_pesos[i] += vet_pes_obj[obj];
                break;
            }
        }
    }
}

void calcular_FOBIN(SolucaoBIN& s){

    s.fo = 0;
    for(int i = 0; i < num_moc; i ++){
        int peso = 0;
        for (int j = 0; j < num_obj; j ++){
            /*if(s.mat_sol[i][j] == 1){
                s.fo += vet_val_obj[j];
            }*/

            s.fo += vet_val_obj[j] * s.mat_sol[i][j];//-> Mais rápido do que a condicional!
            peso += vet_pes_obj[j] * s.mat_sol[i][j];
        }

        s.fo -= PESO_CAP * MAX(0, peso - vet_cap_moc[i]);
        //Essa condição max, retorna ZERO se o valor não passar da capacidade isso é se pesso < vet_..
        //Essa condição max, retorna um valor > 0 se o valor passar da capacidade isso é pesso > vet_..
        /*if (peso > vet_cap_moc[i])
        {
            s.fo -= PESO_CAP * (peso - vet_cap_moc[i]);//-> Pesso que passa em relação a capacidade da mochila 
        }*/

    }
    for (int j = 0; j < num_obj; j ++){
        int qtd = 0;
        for(int i = 0; i < num_moc; i ++){
            qtd += s.mat_sol[i][j];
        }
        s.fo -= PESO_DUP * MAX(0, qtd - 1);//-> Nessa parte verificamos se o obj esta em mais de uma se qtd for 2 (maximo possivel pois temos duas mochilas) qtd - 1é maior que 0 logo a multiplicação vai acontecer e o valor será inflado!
    }
}

void escrever_solBIN(SolucaoBIN& s){
    printf("\n\nFO: %d\n", s.fo);

    for(int i = 0; i < num_moc; i ++){

        for(int j = 0; j < num_obj; j ++){
            printf("%d ", s.mat_sol[i][j]);
        }
        printf("\n");
    }

}

void ler_dados(char* arq){
    FILE* f = fopen(arq, "r");
    fscanf(f, "%d %d", &num_obj, &num_moc);//-> Le os dois primeiros inteiros 
    for(int j = 0;  j < num_obj; j++){
        fscanf(f, "%d", &vet_val_obj[j]);//Lê a primeira linha do vetor (pula automaticamente para  aproxima linha! o flag espera um inteiro e pula)
    }

    for(int j = 0;  j < num_obj; j++){
        fscanf(f, "%d", &vet_pes_obj[j]);
    }

    for(int i = 0;  i < num_moc; i++){
        fscanf(f, "%d", &vet_cap_moc[i]);
    }

    fclose(f);
}

void testar_dados(char* arq){
    FILE* f; 
    if (strcmp(arq, "") == 0){//-> strcmp compara duas strings
        f = stdout;//vai endereçar a sua tela primp para análise, ou seja, os dados o aqruivo vão ser direicionados para a tela. Isso é um "tast flag"

    }else{
        f = fopen(arq, "w");//"w" para leitura
    }
    fprintf(f, "%d %d\n", num_obj, num_moc);//-> Le os dois primeiros inteiros 
    for(int j = 0;  j < num_obj; j++){
        fprintf(f, "%d ", vet_val_obj[j]);//Le 
    }
    fprintf(f, "\n");

    for(int j = 0;  j < num_obj; j++){
        fprintf(f, "%d ", vet_pes_obj[j]);
    }
    fprintf(f, "\n");

    for(int i = 0;  i < num_moc; i++){
        fprintf(f, "%d ", vet_cap_moc[i]);
    }

    if (strcmp(arq, "") != 0){//-> vai verificar se é um arquivo ou a tela, se for != "" temos um arquivo texto logo temos que fechar
        fclose(f);
    }
}

void calcular_FO(Solucao& s){

    s.fo = 0;
    memset(&s.vet_pesos, 0, sizeof(s.vet_pesos));
    for(int j = 0; j < num_obj; j ++){
        
        int moc = s.vet_sol[j];
        if (moc == -1){
            continue;//Pula tudo e vai para próxima iteração do laço!

        }
        s.fo += vet_val_obj[j];
        s.vet_pesos[moc] += vet_pes_obj[j];
    }
    for(int i = 0; i < num_moc; i ++){
        s.fo -= PESO_CAP * MAX(0, s.vet_pesos[i] - vet_cap_moc[i]);
    }
}

void escrever_sol(Solucao& s){
    printf("\n\nFO: %d\n", s.fo);

    for(int j = 0; j < num_obj; j ++){
        printf("%d ", s.vet_sol[j]);
    }

}