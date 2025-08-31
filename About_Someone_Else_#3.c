#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {

    char name[30],color[30];
    int marime;
    struct node * next;

};

struct node * new_node(char n[], char c[], int m){

    struct node * nou = NULL;
    nou = (struct node *)malloc(sizeof(struct node));

    strcpy( nou -> name, n);
    strcpy( nou -> color, c);
    nou -> marime = m;
    nou -> next = NULL;

    return nou;

}

struct node * insert(struct node * head, char n[], char c[], int m){

    struct node * ptr = head, * nou = NULL;
    nou = new_node(n,c,m);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr -> next;

    ptr -> next = nou;

    return head;

}

// ----------DISPLAY-----------

void display(struct node * head){

    struct node * ptr = head;
    while(ptr){

        printf("%s %d %s\n", ptr -> name, ptr -> marime, ptr -> color);
        ptr = ptr -> next ;

    }

}

void display_case2(struct node * head, int m){

    struct node * ptr = head;
    while(ptr){

        printf("%s %d %s %d\n", ptr -> name, ptr -> marime, ptr -> color, m);
        ptr = ptr -> next ;

    }

}

// --------CALCULE--------

int get_index(struct node * nod, int dim){

    int index = 0;
    for(int i = 0; i< strlen(nod -> name); i++) index += nod -> name [i];
    for(int i = 0; i< strlen(nod -> color); i++) index += nod -> color [i];
    index += nod -> marime;

    return index % dim;

}

int comparare(struct node * head1, struct node * head2){
    if( head1 && head2 )
        if( strcmp( head1-> name, head2 -> name) == 0 && strcmp( head1-> color, head2 -> color) == 0 && head1 -> marime == head2 -> marime )
                    return 1;
    if( head1 == NULL && head2 == NULL) return 1;
        
        return 0;

}







int main(){

    int comanda, marime,dim_max,dim;
    char culoare[30],nume[30];

    printf("Input: ");
    scanf("%d%d", &dim_max, &dim);

    struct node * hashmap[dim_max], *aux = NULL, *lista = NULL; 

    for ( int i = 0; i< dim_max; i++){
        hashmap[i] = NULL;
    }

    for ( int i = 0; i < dim; i++){

        scanf("%s%d%s", nume, &marime, culoare);
        getchar();

        lista = insert(lista, nume, culoare, marime);
        aux = new_node(nume,culoare,marime);
        hashmap[get_index(aux, dim_max)] = insert(hashmap[get_index(aux, dim_max)], nume, culoare, marime);

    }

    scanf("%d", &comanda);

    switch(comanda){

        case 1:{

            display(lista);

            break;
        }

        case 2:{

            for (int i = 0; i< dim_max ; i++){

                if(hashmap[i]) display_case2(hashmap[i],i);

            }

            break;
        }

        case 3:{

            int m=dim - 1, ok, is_going = 1;

           while(is_going){

                m++;

                // creare open adressing
                struct node * hashmap_openadressing[m], *ptr = lista;
                for (int i = 0 ;i < m; i++) hashmap_openadressing[i] = NULL;

                while(ptr){

                    if( !hashmap_openadressing[get_index(ptr, m)] ) 
                        hashmap_openadressing[get_index(ptr, m)] = insert(hashmap_openadressing[get_index(ptr, m)], ptr -> name, ptr -> color, ptr -> marime);
                    else {
                        for ( int i = get_index(ptr, m) + 1; i < m; i++){

                            ok = 0;
                            if( !hashmap_openadressing[i] ) {
                                hashmap_openadressing[i] = insert(hashmap_openadressing[i], ptr -> name, ptr -> color, ptr -> marime);
                                ok = 1;
                                break;
                            }

                        }

                        if (!ok) {

                            for(int i = 0; i < get_index(ptr, m); i++){
                                if( !hashmap_openadressing[i] ) {
                                    hashmap_openadressing[i] = insert(hashmap_openadressing[i], ptr -> name, ptr -> color, ptr -> marime);
                                    break;
                                }
                            }

                        }
                    }

                    ptr = ptr -> next;
                }

                // for(int i = 0 ;i< m; i++){
                //     display(hashmap_openadressing[i]);
                // }

                // printf("\n\n");


                // creare chaining

                struct node * hashmap_chaining[m];
                for ( int i =0; i< m ; i++) hashmap_chaining[i] = NULL; 

                ptr = lista;
                while(ptr){

                    hashmap_chaining[get_index(ptr, m)] = insert(hashmap_chaining[get_index(ptr, m)], ptr -> name, ptr -> color,ptr -> marime);

                    ptr = ptr -> next ;
                }

                // for(int i = 0; i< m ; i++){
                //     display(hashmap_chaining[i]);
                // }

                is_going = 0;
                for ( int i = 0; i < m; i++){
                        if ( comparare(hashmap_chaining[i], hashmap_openadressing[i]) == 0 ){
                            is_going = 1;
                            break;
                        }
                }

        }

        printf("%d", m);

            break;
        }

    }

}