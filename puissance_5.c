#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

enum cell { BLUE, RED, NONE };
typedef enum cell cell;

struct grille {cell** tab; int first_col; int last_col ; int h; };
typedef struct grille grille;


void print_cell(cell c) {
    if (c == BLUE)
        printf("🔵");
    if (c == RED)
        printf("🔴");
    if (c == NONE)
        printf("  ");
}

void print_line(int n, char c) {
    for (int i = 0; i  < n; i++) {
        printf("%c", c) ;
    }
}

void affichage_infini(cell b, cell n, cell r){
    
    cell cinq[5][5] = {
        { r, r, r, r, n } ,
        { r, n, n, n, n } ,
        { r, r, r, r, n } ,
        { n, n, n, n, r } ,
        { r, r, r, r, n }
    } ;

    cell inf[4][10] = {
        { n, b, b, b, n, b, b, b, n, n } ,
        { b, n, n, n, b, n, n, n, n, b } ,
        { b, n, n, n, b, n, n, n, n, b } ,
        { n, b, b, b, n, b, b, b, n, n }
    } ;
    
    for (int i = 0; i < 5; i++) {
        print_line(18, ' ') ;
        for (int j = 0; j < 5; j++) {
            print_cell(cinq[i][j]) ;
        }
        printf("\n") ;
    }
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 10; j++) {
            print_cell(inf[i][j]) ;
        }
        printf("\n") ;
    }
}



grille create_Plateau(){
    cell** Plateau = malloc(sizeof(cell*)*10) ;
    for (int i=0; i<10 ;i++) {
        Plateau[i] = malloc(sizeof(cell)*10) ;
        for (int j=0; j<10; j++) {
            Plateau[i][j] = NONE ;
        }
    }
    grille P = {Plateau, -5, 4, 10};
    return P;
}


grille resize_col(grille Plateau, int ColoneJ) {
    cell** new_tab = malloc(sizeof(cell*) * Plateau.h) ;
    grille new_Plateau = {new_tab, Plateau.first_col, Plateau.last_col, Plateau.h} ;
    if (ColoneJ < Plateau.first_col) {
        int new_len = Plateau.last_col - ColoneJ + 1 ;
        for (int i=0; i < Plateau.h; i++) {
            new_tab[i] = malloc(sizeof(cell) * new_len);
            for (int j = ColoneJ; j <= Plateau.last_col; j++){
                if (j < Plateau.first_col){
                    new_tab[i][j-ColoneJ] = NONE;
                }else{
                    new_tab[i][j-ColoneJ] = Plateau.tab[i][j-Plateau.first_col];
                }
            }
        }
        new_Plateau.first_col = ColoneJ;
    } else {
        int new_len = ColoneJ-Plateau.first_col+1;
        for (int i=0; i<Plateau.h; i++) {
            new_tab[i] = malloc( sizeof(cell)*new_len );
            for (int j=Plateau.first_col; j<=ColoneJ; j++) {
                if (j < Plateau.last_col){
                    new_tab[i][j-Plateau.first_col] = Plateau.tab[i][j-Plateau.first_col];
                }else{
                    new_tab[i][j-Plateau.first_col] = NONE;
                }
            }
        }
        new_Plateau.last_col = ColoneJ;
    } 

    for (int i = 0; i < Plateau.h; i++){
        free(Plateau.tab[i]);
    }
    free(Plateau.tab);

    return new_Plateau;
}


grille resize_ligne(grille Plateau){
    cell** new_tab = malloc( sizeof(cell*)*(Plateau.h+1) ) ;
    grille new_Plateau = {new_tab, Plateau.first_col, Plateau.last_col, Plateau.h+1};
    for (int i=0; i<new_Plateau.h; i++){
        new_tab[i] = malloc( sizeof(cell)*(Plateau.last_col-Plateau.first_col+1) );
        for (int j=Plateau.first_col; j<=Plateau.last_col; j++){
            if (i==0){
                new_tab[i][j-Plateau.first_col] = NONE;
            }else{
                new_tab[i][j-Plateau.first_col] = Plateau.tab[i-1][j-Plateau.first_col];
            }
        }
    }

    for (int i = 0; i < Plateau.h; i++){
        free(Plateau.tab[i]);
    }
    free(Plateau.tab);

    return new_Plateau;
}


void print_Plateau(grille Plateau, int col, int row) {

    for (int i=Plateau.h-row-10; i < Plateau.h-row; i++){
        for (int j=col; j<col+10; j++){
            printf("  ");
            if (j-5<Plateau.first_col || j-5>Plateau.last_col || i<0){
                print_cell((cell)2);
            }else{
                print_cell(Plateau.tab[i][j-5-Plateau.first_col]) ;
            }
            printf(" ");
        }
        printf("\n");
    }
        
    printf(" %d                  %d                  %d",-5, 0, 4);
    printf("\n");

}


int nb_jt_hor(grille Plateau, int joueur, int col, int row){
    int i_g = col-1;
    int i_d = col+1;
    int compteur_g = 0;
    int compteur_d = 0;

    while (i_g >= Plateau.first_col && Plateau.tab[row][i_g-Plateau.first_col]==(cell)(joueur%2)){
        i_g --;
        compteur_g ++;
    }
    while (i_d <= Plateau.last_col && Plateau.tab[row][i_d-Plateau.first_col]==(cell)(joueur%2)){
        i_d ++;
        compteur_d ++;
    }

    return compteur_g + compteur_d;
}


int nb_jt_vert(grille Plateau, int joueur, int col, int row){
    int i_b = row+1;
    int compteur_b = 0;

    while (i_b<Plateau.h && Plateau.tab[i_b][col-Plateau.first_col]==(cell)(joueur%2)){
        i_b ++;
        compteur_b ++;
    }
    
    return compteur_b;
}


int diag_1(grille Plateau, int joueur, int col, int row){
    int i_b_d = row+1;
    int j_b_d = col+1;
    int compteur_b_d = 0;
    int i_h_g = row-1;
    int j_h_g = col-1;
    int compteur_h_g = 0;

    while (i_b_d<Plateau.h && j_b_d<=Plateau.last_col && Plateau.tab[i_b_d][j_b_d-Plateau.first_col]==(cell)(joueur%2)){
        i_b_d ++;
        j_b_d ++;
        compteur_b_d++;
    }
    while (i_h_g>=0 && j_h_g>=Plateau.first_col && Plateau.tab[i_h_g][j_h_g-Plateau.first_col]==(cell)(joueur%2)){
        i_h_g --;
        j_h_g --;
        compteur_h_g ++;
    }
    
    return compteur_b_d + compteur_h_g;
}


int diag_2(grille Plateau, int joueur, int col, int row){
    int i_b_g = row+1;
    int j_b_g = col-1;
    int compteur_b_g = 0;
    int i_h_d = row-1;
    int j_h_d = col+1;
    int compteur_h_d = 0;

    while (i_b_g<Plateau.h && j_b_g>=Plateau.first_col && Plateau.tab[i_b_g][j_b_g-Plateau.first_col]==(cell)(joueur%2)){
        i_b_g ++;
        j_b_g --;
        compteur_b_g ++;
    }
    while (i_h_d>=0 && j_h_d<=Plateau.last_col && Plateau.tab[i_h_d][j_h_d-Plateau.first_col]==(cell)(joueur%2)){
        i_h_d --;
        j_h_d ++;
        compteur_h_d ++;
    }
    
    return compteur_b_g + compteur_h_d;
}



bool Victoire(grille Plateau, int joueur, int col, int row) {
    int vertical = nb_jt_vert(Plateau,joueur,col,row);
    int horizontal = nb_jt_hor(Plateau,joueur,col,row);
    int diagonal_1 = diag_1(Plateau,joueur,col,row);
    int diagonal_2 = diag_2(Plateau,joueur,col,row);

    if (vertical>=4 || horizontal>=4 || diagonal_1>=4 || diagonal_2>=4 ){
        return true;
    }
    return false;
}


grille play(grille Plateau, int joueur, int* colFinal, int* rowFinal, char* name_j1, char* name_j2) {
    int col;
    if (joueur%2==0){
        printf("\nC'est au tour de %s de jouer.\n", name_j1);
    }else{
        printf("\nC'est au tour de %s de jouer.\n", name_j2);
    }
    printf("Où Voulez-vous jouer ?");
    scanf("%d", &col) ;
    if (col>Plateau.last_col || col<Plateau.first_col) {
        Plateau = resize_col(Plateau, col);
        if (col<Plateau.first_col){
            Plateau.tab[9][0] = (cell)((joueur+1)%2);
        }else{
            print_cell(Plateau.tab[9][col-Plateau.first_col]);
            Plateau.tab[9][col-Plateau.first_col] = (cell)((joueur+1)%2);
        }
        *rowFinal = 9;
    } else if (Plateau.tab[0][col-Plateau.first_col]!=NONE) {
        Plateau = resize_ligne(Plateau);
        Plateau.tab[0][col-Plateau.first_col] = (cell)((joueur+1)%2);
        *rowFinal = 0;
    } else { 
        int i = 0 ;
        while(i<10 && Plateau.tab[i][col-Plateau.first_col] == NONE) {
            print_cell(Plateau.tab[i][col-Plateau.first_col]);
            i++;
        }
        Plateau.tab[i-1][col-Plateau.first_col] = (cell)((joueur+1)%2);
        *rowFinal=i-1;
    }
    *colFinal = col;
    return Plateau;
}



void jeu(char* name_j1, char* name_j2) {
    grille Plateau = create_Plateau();
    int col = 0;
    int row = 0;
    int x,y;
    print_Plateau(Plateau, col, row);
    bool partie = true;
    int joueur = 0;
    while (partie) {
        Plateau = play(Plateau, joueur, &x, &y, name_j1, name_j2);
        system("clear");
        joueur++;
        print_Plateau(Plateau, col, row);
        if (Victoire(Plateau,joueur,x,y)){
            partie = false;
            if (joueur%2==0){
                printf("\n%s a gagné.\nFélicitations ! ᕙ༼*◕_◕*༽ᕤ ", name_j2);
            }else{
                printf("\n%s a gagné.\nFélicitations ! ᕙ༼*◕_◕*༽ᕤ", name_j1);
            }
            free(name_j1);
            free(name_j2);
            for (int i = 0; i < Plateau.h; i++){
                free(Plateau.tab[i]);
            }
            free(Plateau.tab);
        }
    }
}


void menu(){
    printf("\n") ;
    printf("\n") ;
    char c;
    printf("Bienvenue. Voulez-vous jouer ?\n");
    printf("(Pressez 'p' si oui, 'q' si non.)\n");
    scanf("%c", &c);
    while (c != 'p' && c != 'q'){
        printf("Votre syntaxe est invalide (✖╭╮✖) , rééssayez s'il vous plaît.\n");
        scanf("%c", &c);
    }
    
    if (c=='p'){
        system("clear");
        char* name_j1 = malloc(sizeof(char) * 30) ;
        char* name_j2 = malloc(sizeof(char) * 30) ;
        printf("Entrez le nom du premier joueur : ") ;
        scanf("%s", name_j1) ;
        printf("Et le second joueur : ") ;   
        scanf("%s", name_j2) ;
        printf("C'est noté, les joueurs s'appellent : \n") ;
        printf("\t J1 : %s\n\t J2 : %s\n", name_j1, name_j2) ;
    
        jeu(name_j1, name_j2);

    }else{
        printf("\nAu revoir. A bientôt !!! (づ｡◕‿‿◕｡)づ ");
    }
}


int main () {
    cell b = BLUE;
    cell r = RED; 
    cell n = NONE;

    affichage_infini(b, n, r);
    menu();

    return 0;
}