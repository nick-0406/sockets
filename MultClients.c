#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>

#define PORT 2020
#define LONGMAX 100
#define ERROR -1

char* choix[] = {"pierre", "feuille", "ciseau"};

int comparer(int a, int b){
    return (a == b)? 0: ((a-b == -2) || (a-b == 1))? 1:2;
}

void jouer_partie(int clientA, int clientB){
    char msg[LONGMAX];
    int ack;
    int scoreA = 0, scoreB = 0;

    for(int jeu = 1; jeu <= 3; jeu++){
        int choixA, choixB;
        recv(clientA, msg, LONGMAX, 0);
        choixA = atoi(msg);
        recv(clientB, msg, LONGMAX, 0);
        choixB = atoi(msg);
        int res = comparer(choixA, choixB);
        if(res == 1) scoreA++;
        else if(res == 2) scoreB++;
        sprintf(msg,"jeu[%d]: A:%s vs B:%s => %s",
            jeu,choix[choixA],choix[choixB],
            (res==0) ? "Egalite" : (res==1) ? "A gagne" : "B gagne");

        send(clientA, msg, strlen(msg)+1, 0);

        send(clientB, msg, strlen(msg)+1, 0);
    }

    if(scoreA > scoreB)
        strcpy(msg, "RESULTAT FINAL : A gagne");
    else if(scoreB > scoreA)
        strcpy(msg, "RESULTAT FINAL : B gagne");
    else
        strcpy(msg, "RESULTAT FINAL : Egalite");
    do{
        ack = send(clientA, msg, strlen(msg)+1, 0);
    }while(ack<0);
    do{
        ack = send(clientB, msg, strlen(msg)+1, 0);
    }while(ack<0);
   

    char repA, repB;
    memset(msg, 0x0, LONGMAX);
    if(recv(clientA, msg, LONGMAX, 0)<0)
        return ERROR;
    repA = msg[0];
    memset(msg, 0x0, LONGMAX);
    if(recv(clientB, msg, LONGMAX, 0)<0)
        return ERROR;
    repB = msg[0];

    if(repA == 'y' && repB == 'y'){
        jouer_partie(clientA, clientB);
    } else {
        close(clientA);
        close(clientB);
        exit(0);
    }
}

int main(){
    int sd, client;
    struct sockaddr_in servAddr, cliAddr;
    unsigned int  cliLen;

    int attente = -1;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if(sd <0){
        printf("socket non cree\n");
        return ERROR;
    }
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(PORT);
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sd, (struct sockaddr*)&servAddr, sizeof(servAddr));
    listen(sd, 5);
    printf("Serveur en attente sur port %d\n", PORT);

    while(1){
        cliLen = sizeof(cliAddr);
        client = accept(sd, (struct sockaddr*)&cliAddr, &cliLen);
        printf("Client connecte : %s\n", inet_ntoa(cliAddr.sin_addr));

        if(attente == -1){
            attente = client;
            send(client, "En attente d'un autre joueur...\n", 35, 0);
        } else {
            int clientA = attente;
            int clientB = client;
            attente = -1;
            pid_t pid = fork();
            if(pid == 0){
                close(sd);
                jouer_partie(clientA, clientB);
            } else {
                close(clientA);
                close(clientB);
            }
        }
    }

    return 0;
}