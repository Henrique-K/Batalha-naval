#include <stdio.h>
//define a matrix do tabuleiro
int tabuleiro[10][10]={
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,},
    {0,0,0,0,0,0,0,0,0,0,}
};

//define o array dos navios
int navio_0[3] = {3,3,3};
int navio_1[3] = {3,3,3};
int navio_2[3] = {3,3,3};
int navio_3[3] = {3,3,3};

//define a matriz das habilidades
int cruz[5][5]={
    {0,0,1,0,0},
    {0,0,1,0,0},
    {1,1,1,1,1},
    {0,0,1,0,0},
    {0,0,1,0,0}
};

int cone[3][5]={
    {0,0,1,0,0},
    {0,1,1,1,0},
    {1,1,1,1,1}
};

int octaedro[3][3]={
    {0,1,0},
    {1,1,1},
    {0,1,0}
};

//define as funcoes que vao ser usadas(para manter a organizacao)
void tabuleiro_print();
void posicionar();
void habilidade();

int main(){
    //emprime o tebuleiro
    tabuleiro_print();

    /*
    "posicionar(x,y,hori,vert,navio);" posiciona os navios
    x define a coluna
    y define a linha
    hori define a direcao horizontal, esquerda é -1, direita é 1 e 0 nao muda nada 
    vert define a direcao vertical, cima é -1, baixo é 1 e 0 nao muda nada 
    navio define o vetor que sera usado (o vetor tem que ter 3 variaveis)
    * É possivel poscionar navios na diagonal, desde que o valor hori e vert sejam diferentes de 0
    * Qualquer outros numeros alem de "1,0,-1" nao sao permitidos no hori e vert
    * X e Y devem ser menores do que 9
    */
    posicionar(0,0,1,0,navio_0);
    posicionar(9,9,0,-1,navio_1);
    posicionar(5,2,1,1,navio_2);
    posicionar(4,6,-1,1,navio_3);

    tabuleiro_print();

    /*
    "habilidade(x,y,)"
    x define a coluna
    x deve ser maior que 0 e maior que 9
    y define a linha
    y deve ser maior que 0 e maior que 9
    a habilidade é lancada no meio do vetor x,y
    matriz_x define o tamanho da matriz interna no angulo horizontal(deve ser na mesma ordem e tamanho que a matriz original)
    matriz_y define o tamanho da matriz interna no angulo vertical(deve ser na mesma ordem e tamanho que a matriz original)
    matriz_x(y) é usado para centralizar e definir tamanho
    habi define a habilidade que sera usada
    */
    habilidade(3,7,3,3,octaedro);
    habilidade(2,2,5,5,cruz);
    habilidade(7,8,3,5,cone);

    tabuleiro_print();

    return 0;
}

void tabuleiro_print (){
    printf("\n");
    //emprimi otabuleiro de um em um , a cada 10 digitos uma nova linha
    for(int i = 0; i < 10;i++){
        for(int j = 0; j < 10;j++){
            printf("%d  ",tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void habilidade(int x, int y, int matriz_y, int matriz_x, int Habi[matriz_y][matriz_x]){   
    //garante que a habilidade seja usada dentro do tabuleiro
    //ve se o valor y é valido
    if (y<=9 && y>=0){
        //ve se o valor x é valido
        if (x<=9 && x>=0){
            //circula as matrizes
            for(int i=0 ; i<matriz_y ; i++){
                for(int j=0; j<matriz_x ; j++){
                    //escaneia as matrizes e substitui o 1 pelo 5
                    if(Habi[i][j]==1){
                        tabuleiro[y+i-(matriz_y/2)][x+j-(matriz_x/2)] = 5;
                    }
                }
            }
        }else{printf("Escolha um valor para x de, 0 a 9\n");}
    }else{printf("Escolha um valor para y de, 0 a 9\n");}
}

void posicionar(int x, int y, int hori, int vert,int array[3]){
    //variaveis para checar se os valores sao permitidos
    int valido[3] = {-1,0,1};
    int checkx = 0;
    int checky = 0;
    int checkhor = 0;
    int checkver = 0;

    //ve se o valor x é valido
    if (x<=9 && x>=0){
        checkx = 1;
    }else{printf("Escolha um valor para x de, 0 a 9\n");}
    
    //ve se o valor y é valido
    if (y<=9 && y>=0){
        checky = 1;
    }else{printf("Escolha um valor para y de, 0 a 9\n");}

    //ve se os valores hori e vert sao validos
    for (int i=0; i<3 ;i++){
        if (valido[i] == hori){checkhor = 1;}
        if (valido[i] == vert){checkver = 1;}
    }

    //notifica o usuario se os valores hori e vert sao invalidos
    if(!checkhor){printf("Escolha um valor valido para hori de, -1 ou 0 ou 1\n");}
    if(!checkver){printf("Escolha um valor valido para vert de, -1 ou 0 ou 1\n");}
    
    //verifica se os valores cadastrados sao validos
    if(checkx && checky && checkhor && checkver){
        //certifica que o navio esteja dentro do tabuleiro para posicionalo
        if(((x + (3*hori))<=10)&&((y + (3*vert))<=10)){
            int t = 0;
            //checa para ver se ja nao essiste um navio no local
            for (int i=0, xt=x, yt=y ;i < 3; i++){
                if(tabuleiro[y][x] != 0){t++;}
                xt=xt+hori;
                yt=yt+vert;
            }
            //certifica que o navio nao seja colocado em cima de outro
            if(t == 0){
                for (int i=0;i < 3; i++){
                    tabuleiro[y][x] = array[i];
                    x=x+hori;
                    y=y+vert;
                }
            }else{printf("O navio %d,%d esta em cima de outro navio\n",x,y);}
        }else{printf("O navio %d,%d esta fora do tabuleiro\n",x,y);}
    }
}
