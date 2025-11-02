#include <stdio.h>
#include <stdlib.h>

struct elementlist {
    int value;
    struct elementlist* suivant;
};

struct elementlist* create_element(int value){
    struct elementlist *nov = (struct elementlist*) malloc (sizeof(struct elementlist));

    nov -> value = value;
    nov -> suivant = NULL;
    return nov;
}
void displayelement(struct elementlist* list){ 
    struct elementlist *nov = list;
    while(nov != NULL){
        printf("%d ---> ",nov -> value);
        nov = nov -> suivant;
    }
    printf ("NULL\n");
}

struct elementlist* inser_element_beginning(struct elementlist*list, int value){
    struct elementlist*nov = create_element(value);
    if(list != NULL){
        nov -> suivant = list;
        list = nov;
    }
        return nov;
    }
int listsize(struct elementlist*list){
    struct elementlist*nov = list;
    int taille = 0;

    while(nov != NULL){
        nov = nov->suivant;
        taille++;
    }
    return taille;
}
struct elementlist* inser_element_middle(struct elementlist*list, int value, int position){
    struct elementlist*nov = create_element(value);
    if(list == NULL)
        return nov;

    int taille = listsize(list);
    if(position < 1 || position > taille + 1){
        printf("the position is invalid \n");
        return list;
    } 
    if(position == 0){
        nov -> suivant = list;
        list = nov;
        return list;}
    struct elementlist*auxiliare = list;
    for( int index = 1 ; index < position - 1 ; index++){
        auxiliare = auxiliare -> suivant;}
        nov -> suivant = auxiliare -> suivant;
        auxiliare -> suivant = nov;
        return list;        
}

struct elementlist* inser_element_end(struct elementlist*list,int value){
    struct elementlist *nov = create_element(value);
    struct elementlist *auxiliare;
    if (list == NULL)
        return nov;
    auxiliare = list;    
    while(auxiliare -> suivant != NULL){
        auxiliare = auxiliare -> suivant;
    }
    auxiliare -> suivant = nov;
    return list;
}

struct elementlist* delete_element(struct elementlist* list) {
    struct elementlist *temp = list;
    struct elementlist *prev = NULL;

    while (temp != NULL && temp->value == 15) {
        list = temp->suivant;
        free(temp);
        temp = list;
    }

    while (temp != NULL) {
        if (temp->value == 15) {
            prev->suivant = temp->suivant;
            free(temp);
            temp = prev->suivant;
        } else {
            prev = temp;
            temp = temp->suivant;
        }
    }

    return list;   
}
struct elementlist* delete_beginning(struct elementlist* list) {
    if (list == NULL) return NULL;

    struct elementlist* temp = list;
    list = list->suivant;
    free(temp);
    return list;
}

// Supprimer à la fin
struct elementlist* delete_end(struct elementlist* list) {
    if (list == NULL) return NULL;
    if (list->suivant == NULL) {
        free(list);
        return NULL;
    }

    struct elementlist* temp = list;
    while (temp->suivant->suivant != NULL) {
        temp = temp->suivant;
    }
    free(temp->suivant);
    temp->suivant = NULL;
    return list;
}

// Supprimer au milieu (position)
struct elementlist* delete_middle(struct elementlist* list, int position) {
    if (list == NULL || position < 1) return list;
    if (position == 1) return delete_beginning(list);

    struct elementlist* temp = list;
    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->suivant;
    }

    if (temp == NULL || temp->suivant == NULL) return list;

    struct elementlist* toDelete = temp->suivant;
    temp->suivant = toDelete->suivant;
    free(toDelete);
    return list;
}
void trierListeBulle(struct elementlist *list) {
    if (list == NULL || list->suivant == NULL) {
        return; // Si la liste est vide ou contient 1 seul élément, pas besoin de trier
    }

    int swapped;
    struct elementlist *temp;
    struct elementlist *last = NULL;

    do {
        swapped = 0;
        temp = list;

        // Parcours de la liste, et comparaison avec l'élément suivant
        while (temp->suivant != last) {
            if (temp->value > temp->suivant->value) {
                // Échanger les valeurs
                int tempValue = temp->value;
                temp->value = temp->suivant->value;
                temp->suivant->value = tempValue;
                swapped = 1;
            }
            temp = temp->suivant;
        }
        last = temp; // Le dernier élément trié
    } while (swapped); // Répéter tant qu'un échange a été fait
}


int main (){

    struct elementlist*list = NULL;
    list = inser_element_beginning(list,44);
    list = inser_element_beginning(list,1);
    list = inser_element_beginning(list,15);
    list = inser_element_middle(list,3,3);
    list = inser_element_beginning(list,15);
    list = inser_element_beginning(list,1345);
    list = inser_element_beginning(list,1225);
    list = inser_element_end(list,2);
    list = inser_element_end(list,15);
    list = delete_element(list);
    displayelement(list);

    trierListeBulle(list);
    displayelement(list);
    return 0;
}