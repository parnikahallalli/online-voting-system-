#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

Voter* voterHead = NULL;
Candidate* candidateRoot = NULL;

int main() {
    int choice;
    do {
        printf("\n\n====== ONLINE VOTING SYSTEM ======\n");
        printf("1. Register Voter\n");
        printf("2. Register Candidate\n");
        printf("3. Cast Vote\n");
        printf("4. Search Voter\n");
        printf("5. Search Candidate\n");
        printf("6. Display Results\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: voterHead = registerVoter(voterHead); break;
            case 2: candidateRoot = registerCandidate(candidateRoot); break;
            case 3: castVote(voterHead, candidateRoot); break;
            case 4: searchVoter(voterHead); break;
            case 5: searchCandidate(candidateRoot); break;
            case 6: displayResults(candidateRoot); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);
    return 0;
}