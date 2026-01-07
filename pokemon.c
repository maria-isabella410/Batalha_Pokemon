#include <stdio.h>
#include <string.h> // biblioteca para usar o strcpy()
#include <stdlib.h>
#include <time.h> //biblioteca para usar o random()

// ------------------LETICIA--------------------
//cria os tipos dos pokemons
typedef enum{
    GRAMA,
    FOGO,
    AGUA,
    ELETRICO,
    DRAGAO,
    PSIQUICO,
    NORMAL
} Tipo; // -> apelido do enum


typedef struct{
  char nome[30];
  Tipo tipoAtk;
  int categoria; //1-fisico 2-especial
  int dano;
  float acc;
} Golpe;



//estrutura que cria os pokemons
typedef struct{
    char nome[20];
    Tipo tipo;
    int hp;
    int atkFisico;
    int defFisica;
    int atkEspecial;
    int defEspecial;
    int speed;
    Golpe golpes[4];
} Pokemon; // -> apelido do struct


//Estrutura que cria os treinadores
typedef struct{
char nome[10];
int idade;
Pokemon pokemons[3]; // chama o struct Pokemon e cria um vetor tamanho 3
} Treinador; 


//converte o numero do tipo para string
void converteTipo(int tipo, char tipoNome[]){
    if(tipo == 0) strcpy(tipoNome,"GRAMA"); //strcpy copia o valor "GRAMA" para tipoNome[] caso tipo seja 0
      if(tipo == 1) strcpy(tipoNome,"FOGO");
      if(tipo == 2) strcpy(tipoNome,"AGUA");
      if(tipo == 3) strcpy(tipoNome,"ELETRICO");
      if(tipo == 4) strcpy(tipoNome,"DRAGAO");
      if(tipo == 5) strcpy(tipoNome,"PSIQUICO");
      if(tipo == 6) strcpy(tipoNome,"NORMAL");
}

void converteCategoriaAtk(int categ, char categNome[]){
    if(categ == 1) strcpy(categNome, "Fisico");
    if(categ == 2) strcpy(categNome, "Especial");
}

//funcao mostra os dados do pokemon
void mostraPokemon(Pokemon pkm){
    char tipoNome[10];
    converteTipo(pkm.tipo, tipoNome);
    printf("Nome: %s\n", pkm.nome);
    printf("Tipo: %s\n", tipoNome);
    printf("Hp: %d\n", pkm.hp);
    printf("Ataque Fisico: %d\n", pkm.atkFisico);
    printf("Defesa Fisica: %d\n", pkm.defFisica);
    printf("Ataque Especial: %d\n", pkm.atkEspecial);
    printf("Defesa Especial: %d\n", pkm.defEspecial);
    printf("Velocidade: %d\n", pkm.speed);
    printf("\n");
}


//funcao mostra os dados do treinador
void mostraTreinador(Treinador trnd){
    char tipo[10];
    printf("Nome: %s\n", trnd.nome);
    printf("Idade: %d anos\n", trnd.idade);
    printf("Pokemons:\n");
    for(int i = 0; i < 3; i++){
        converteTipo(trnd.pokemons[i].tipo, tipo);
        if(trnd.pokemons[i].hp > 0){
        printf("%d - %s (%s)\n", i + 1, trnd.pokemons[i].nome,  tipo);
        }
    }
    printf("-------------------------------------\n");
}


//decide a ordem de ataque dos pokemons conforme a velocidade
int ordemAtaque(int pkm1Vel, int pkm2Vel){
    if(pkm1Vel > pkm2Vel){
        return 0;
    }else{
        return 1;
    }
}


//funcao que multiplica o dano conforme a efetividade 
float efetividade(Tipo atk, Tipo def){
     if(atk == GRAMA && def == AGUA || atk == AGUA && def == FOGO){
         return 2;
     }
    else if(atk == AGUA && def == GRAMA || atk == AGUA && def == GRAMA || atk == ELETRICO && def == GRAMA || atk == FOGO && def == AGUA){
        return 0.5;
    }
    else{
        return 1;
    }
}

// ------------------LUANA--------------------

//mostra o golpes para selecionar
 void mostraGolpe(Pokemon pokemon, int jogador){
     char categNome[12];
     printf("\n-> Jogador %d voce esta usando %s\n", jogador, pokemon.nome);
     printf("Golpes: \n");
     for(int i = 0; i < 4; i++){
     converteCategoriaAtk(pokemon.golpes[i].categoria, categNome);
         printf("%d - %s (%s) \n", i + 1, pokemon.golpes[i].nome, categNome);
     }
 }

//calcula o dano do ataque
 float calcularDano(Pokemon atacante, Pokemon defensor, int escolhaGolpe){
    float dano;
    float stab = 0;
    escolhaGolpe -= 1;
    int level = 100;
    if(atacante.tipo == atacante.golpes[escolhaGolpe].tipoAtk){ // se o tipo do polemon for igual ao ataque
        stab = 1.5;
    }else{
        stab = 1.0;
    }
    //formula para calcular dano fisico
    if (atacante.golpes[escolhaGolpe].categoria == 1) {
        dano = (((((2.0 * level) / 5 + 2) * atacante.golpes[escolhaGolpe].dano * ((float)atacante.atkFisico / defensor.defFisica)) / 50) + 2) * stab * efetividade(atacante.tipo, defensor.tipo) * (0.85 + (rand() % 16) / 100.0);
        
    }//formula para calcular dano especial
    else if(atacante.golpes[escolhaGolpe].categoria == 2){
        dano = (((((2.0 * level) / 5 + 2) * atacante.golpes[escolhaGolpe].dano * ((float)atacante.atkEspecial / defensor.defEspecial)) / 50) + 2) * stab * efetividade(atacante.tipo, defensor.tipo) * (0.85 + (rand() % 16) / 100.0); //gera numeros aleatorios de 0.85 à 1.00

     }
    return dano;
}
    //aplicar o ataque 
int aplicarAtaque(Pokemon atacante, Pokemon defensor, int tipoAtaque, int hpDefensor){

    float dano = calcularDano(atacante, defensor, tipoAtaque);
    int danoInt = (int)dano; // converte o dano para inteiro
     printf("\n===========================================");
    printf("\n%s causou %d de dano!\n", atacante.nome, danoInt);

    hpDefensor -= danoInt;


    if (hpDefensor <= 0){
        printf("%s foi derrotado!\n", defensor.nome);
    } else {
        printf("%s agora tem %d HP\n", defensor.nome, hpDefensor);
        printf("===========================================\n");
    }

    return hpDefensor;
}


// ------------------MARIA--------------------

int main(){
    srand(time(NULL));// faz com que  cada execução gere um valor aleatorio
    
    //"constroi" o pokemom Bulbasaur e seus golpes;
  Golpe Enfrentar = {"Enfrentar", NORMAL, 1, 40, 1.00};
  Golpe Sementes = {"Bomba de sementes", NORMAL, 1, 90, 0.85};
  Golpe Folha = {"Folha de navalha", GRAMA, 1, 55, 0.95};
  Golpe RaioSolar = {"Raio solar", GRAMA, 2, 120, 1.00};
  Pokemon Bulbasaur = {"Bulbasaur", GRAMA, 45, 49, 49, 65, 65, 45, {Enfrentar, Sementes, Folha, RaioSolar}};

   //"constroi" o pokemom Charmander e seus golpes;
  Golpe Arranhar = {"Arranhar", NORMAL, 1, 40, 1.00};
  Golpe Lanca = {"Lanca chamas", FOGO, 2, 90, 1.00};
  Golpe Brasa = {"Brasa", FOGO, 2, 40, 1.00};
  Golpe Presa = {"Presa de fogo", FOGO, 1, 65, 0.95};
  Pokemon Charmander = {"Charmander", FOGO, 39, 52, 43, 60, 50, 65, {Arranhar, Lanca, Brasa, Presa}};

 //"constroi" o pokemom Dratini e seus golpes;
  Golpe Enrolar = {"Enrolar",NORMAL, 1, 15, 0.90};
  Golpe CaudaDragao = {"Cauda do dragao", DRAGAO, 1, 60, 0.90};
  Golpe Raio= {"Hiper Raio", NORMAL, 2, 150, 1.00};
  Golpe Twister= {"Twister", DRAGAO, 2, 40, 1.00};
  Pokemon Dratini = {"Dratini", DRAGAO, 42, 64, 45, 50, 50, 50, {Enrolar, CaudaDragao, Raio, Twister}};
  
   //"constroi" o pokemom Squirtle e seus golpes;
  Golpe Pistola = {"Pistola de agua", AGUA, 2, 40, 1.00};
  Golpe Giro = {"Giro rapido", NORMAL, 1, 50, 1.00};
  Golpe Cauda = {"Cauda aquatica", AGUA, 1, 90, 0.90};
  Golpe Bomba = {"Bomba hidraulica", AGUA, 2, 110, 0.80};
  Pokemon Squirtle = {"Squirtle", AGUA, 44, 48, 65, 50, 64, 43, {Pistola, Giro, Cauda, Bomba}};
  
   //"constroi" o pokemom Pikachu e seus golpes;
  Golpe Rapido = {"Ataque rapido", NORMAL, 1, 40, 1.00};
  Golpe Fagulha= {"Fagulha", ELETRICO, 1, 65, 1.00};
  Golpe Descarga = {"Descarga", ELETRICO, 2, 80, 1.00};
  Golpe Trovao = {"Trovao", ELETRICO, 2, 110, 0.70};
  Pokemon Pikachu = {"Pikachu", ELETRICO, 35, 55, 40, 50, 50, 90, {Rapido, Fagulha, Descarga, Trovao}};
  
   //"constroi" o pokemom Drowzee e seus golpes;
  Golpe Libra = {"Libra",NORMAL, 1, 40, 1.00};
  Golpe Confusao = {"Confusao", PSIQUICO, 2, 50, 1.00};
  Golpe Psyshock= {"Psyshock", PSIQUICO, 2, 80, 1.00};
  Golpe Visao = {"Visao do futuro", PSIQUICO, 2, 120, 1.00};
  Pokemon Drowzee = {"Drowzee", PSIQUICO, 60, 48, 45, 43, 90, 42, {Libra, Confusao, Psyshock, Visao}};

  

    //"constroi" os treinadores;
  Treinador jogador1 = {"Ash", 10, {Bulbasaur, Charmander, Dratini}};
  Treinador jogador2 = {"Misty", 10, {Squirtle ,Pikachu, Drowzee}};
    
    //batalha
    int turno = 1;
    int pokemon1_idx = 0;
    int pokemon2_idx = 0;
    
    
     int escolhePkmJ1;
    printf("Treinador 1:\n");
    mostraTreinador(jogador1);
    printf("-> Escolha um pokemon para batalhar: ");
    scanf("%d", &escolhePkmJ1);
    Pokemon pkm1 = jogador1.pokemons[escolhePkmJ1-1];
    printf("\n%s, essa é a ficha do seu Pokémon:\n\n", jogador1.nome);
    mostraPokemon(pkm1);
    printf("============================================\n\n");
    
    int escolhePkmJ2;
    printf("Treinador 2:\n");
    mostraTreinador(jogador2);
    printf("->Escolha um pokemon para batalhar: ");
    scanf("%d", &escolhePkmJ2);
    Pokemon pkm2 = jogador2.pokemons[escolhePkmJ2-1];
        printf("\n%s, essa é a ficha do seu Pokémon:\n\n", jogador2.nome);
    mostraPokemon(pkm2);
      printf("==========================================\n\n");



    printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm1.nome, jogador1.nome);
    printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm2.nome, jogador2.nome);
    
                 
    
    while (pokemon1_idx < 3 && pokemon2_idx < 3) {
    printf("\n-------- Turno %d --------\n", turno);

    if(turno > 1){
        int opcaoTrocaPkmJ1;
        if(pokemon1_idx < 2){
        printf("\n-> Jogador 1: 1-Trocar Pokemon  2-Continuar a batalha ");
        scanf("%d", &opcaoTrocaPkmJ1);
       
        if(opcaoTrocaPkmJ1 == 1){
            mostraTreinador(jogador1);
            printf("Escolha o outro pokemon: ");
            scanf("%d", &escolhePkmJ1);
           pkm1 = jogador1.pokemons[escolhePkmJ1-1];
           printf("\n%s, essa é a ficha do seu Pokémon:\n", jogador1.nome);
        mostraPokemon(pkm1);
            printf("============================================\n\n");
             printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm1.nome, jogador1.nome);
        }
        }
        int opcaoTrocaPkmJ2;
         if(pokemon2_idx < 2){
        printf("\n-> Jogador 2: 1-Trocar Pokemon  2-Continuar a batalha ");
        scanf("%d", &opcaoTrocaPkmJ2);
        if(opcaoTrocaPkmJ2 == 1){
            mostraTreinador(jogador2);
            printf("Escolha o outro pokemon: ");
            scanf("%d", &escolhePkmJ2);
          pkm2 = jogador2.pokemons[escolhePkmJ2-1];
          printf("\n%s, essa é a ficha do seu Pokémon:\n", jogador2.nome);
          mostraPokemon(pkm2);
              printf("============================================\n\n");
             printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm2.nome, jogador2.nome);
        }
        }
    }


    int escolhaGolpe1, escolhaGolpe2;

    //ataque por speed
int pkm1_primeiro = ordemAtaque(pkm1.speed, pkm2.speed);

if (pkm1_primeiro == 0) {
    //jogador 1 escolhe golpe
    //printf("\n%s, essa é a ficha do seu Pokémon:\n\n", jogador1.nome);
  // mostraPokemon(pkm1);
    mostraGolpe(pkm1, 1);
    printf("Escolha seu golpe: ");
    scanf("%d", &escolhaGolpe1);

    //pokemon1 ataca primeiro
    pkm2.hp = aplicarAtaque(pkm1, pkm2, escolhaGolpe1, pkm2.hp);

    //jogador 2 só escolhe golpe se ainda estiver vivo
    if (pkm2.hp > 0) {
        //printf("\n%s, essa é a ficha do seu Pokémon:\n", jogador2.nome);
       // mostraPokemon(pkm2);
        mostraGolpe(pkm2, 2);
        printf("Escolha seu golpe: ");
        scanf("%d", &escolhaGolpe2);


        pkm1.hp = aplicarAtaque(pkm2, pkm1, escolhaGolpe2, pkm1.hp);
    }

} else {
    //jogador 2 escolhe golpe
   // printf("\n%s, essa é a ficha do seu Pokémon:\n\n", jogador2.nome);
   // mostraPokemon(pkm2);
    mostraGolpe(pkm2,2);
    printf("Escolha seu golpe: ");
    scanf("%d", &escolhaGolpe2);
   

    //pokemon2 ataca primeiro
    pkm1.hp = aplicarAtaque(pkm2, pkm1, escolhaGolpe2, pkm1.hp);

    //jogador 1 só escolhe golpe se ainda estiver vivo
    if (pkm1.hp > 0) {
      //  printf("\n%s, essa é a ficha do seu Pokémon:\n\n", jogador1.nome);
      // mostraPokemon(pkm1);
        mostraGolpe(pkm1, 1);
        printf("Escolha seu golpe: ");
        scanf("%d", &escolhaGolpe1);
    

        pkm2.hp = aplicarAtaque(pkm1, pkm2, escolhaGolpe1, pkm2.hp);
    }
}
       
       
        
        // salvar os novos HPs de volta ao vetor
        jogador1.pokemons[escolhePkmJ1-1].hp = pkm1.hp;
        jogador2.pokemons[escolhePkmJ2-1].hp = pkm2.hp;

        //derrotas
        if (pkm2.hp <= 0) {
            pokemon2_idx++;
             if (pokemon2_idx == 3) {
            printf("\n%s venceu a batalha!\n", jogador1.nome);
            break;
        }else{
            mostraTreinador(jogador2);
            printf("\nEscolha o outro pokemon para continuar a batalha: ");
            scanf("%d", &escolhePkmJ2);
            pkm2 = jogador2.pokemons[escolhePkmJ2-1];
            printf("\n%s, essa é a ficha do seu Pokémon:\n", jogador2.nome);
        mostraPokemon(pkm2);
            printf("============================================\n\n");
             printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm2.nome, jogador2.nome);
        }
}
        if (pkm1.hp <= 0) {
            pokemon1_idx++;
             if (pokemon1_idx == 3) {
            printf("\n%s venceu a batalha!\n", jogador2.nome);
            break;
        }else{
            mostraTreinador(jogador1);
            printf("\nEscolha o outro pokemon para continuar a batalha: ");
            scanf("%d", &escolhePkmJ1);
            pkm1 = jogador1.pokemons[escolhePkmJ1-1];
            printf("\n%s, essa é a ficha do seu Pokémon:\n", jogador1.nome);
            mostraPokemon(pkm1);
            printf("============================================\n\n");
            printf("=> %s, o Pokémon de %s, entra na batalha!\n", pkm1.nome, jogador1.nome);
        }
}

        turno++;
    }


    return 0;
}