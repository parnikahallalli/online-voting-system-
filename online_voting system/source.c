#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

// Register a voter
Voter* registerVoter(Voter *voterHead) {
    Voter* newVoter = (Voter*)malloc(sizeof(Voter));
    printf("\nEnter Voter ID: ");
    scanf("%d", &newVoter->voterID);
    if(searchVoterByID(voterHead,newVoter->voterID) != NULL){
        printf("Voter ID already exists!\n");
        free(newVoter);
        return voterHead;
    }
    printf("Enter Voter Name: ");
    scanf(" %[^\n]", newVoter->name);
    newVoter->hasVoted = 0;
    newVoter->next = NULL;

    if (voterHead == NULL)
        voterHead = newVoter;
    else {
        Voter* temp = voterHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newVoter;
    }

    printf("Voter Registered Successfully!\n");
    return voterHead;
}

// Register a candidate
Candidate* registerCandidate(Candidate *candidateRoot) {
    int id;
    char name[50];
    printf("\nEnter Candidate ID: ");
    scanf("%d", &id);
    printf("Enter Candidate Name: ");
    scanf(" %[^\n]", name);
    candidateRoot = insertCandidate(candidateRoot, id, name);
    printf("Candidate Registered Successfully!\n");
    return candidateRoot;
}

// Insert into BST
Candidate* insertCandidate(Candidate* root, int id, char* name) {
    if (root == NULL) {
        Candidate* newNode = (Candidate*)malloc(sizeof(Candidate));
        newNode->candidateID = id;
        strcpy(newNode->name, name);
        newNode->votes = 0;
        newNode->left = newNode->right = NULL;
        return newNode;
    }
    if (id < root->candidateID)
        root->left = insertCandidate(root->left, id, name);
    else if (id > root->candidateID)
        root->right = insertCandidate(root->right, id, name);
    else
        printf("Candidate ID already exists!\n");
    return root;
}

// Search voter by ID
Voter* searchVoterByID(Voter *voterHead,int id) {
    Voter* temp = voterHead;
    while (temp != NULL) {
        if (temp->voterID == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Search candidate by ID in BST
Candidate* searchCandidateByID(Candidate* root, int id) {
    if (root == NULL || root->candidateID == id)
        return root;
    if (id < root->candidateID)
        return searchCandidateByID(root->left, id);
    return searchCandidateByID(root->right, id);
}

// Cast a vote
void castVote(Voter *voterHead, Candidate *candidateRoot) {
    int voterID, candidateID;
    printf("\nEnter your Voter ID: ");
    scanf("%d", &voterID);

    Voter* voter = searchVoterByID(voterHead, voterID);
    if (voter == NULL) {
        printf("Voter not found!\n");
        return;
    }
    if (voter->hasVoted) {
        printf("You have already voted!\n");
        return;
    }

    printf("Enter Candidate ID to vote for: ");
    scanf("%d", &candidateID);

    Candidate* candidate = searchCandidateByID(candidateRoot, candidateID);
    if (candidate == NULL) {
        printf("Candidate not found!\n");
        return;
    }

    candidate->votes++;
    voter->hasVoted = 1;
    printf("Vote Cast Successfully for %s!\n", candidate->name);
}

// Search for voter
void searchVoter(Voter *voterHead) {
    int id;
    printf("\nEnter Voter ID to Search: ");
    scanf("%d", &id);
    Voter* voter = searchVoterByID(voterHead, id);
    if (voter == NULL)
        printf("Voter not found!\n");
    else
        printf("Voter ID: %d | Name: %s | Has Voted: %s\n", voter->voterID, voter->name, voter->hasVoted ? "Yes" : "No");
}

// Search for candidate
void searchCandidate(Candidate *candidateRoot) {
    int id;
    printf("\nEnter Candidate ID to Search: ");
    scanf("%d", &id);
    Candidate* candidate = searchCandidateByID(candidateRoot, id);
    if (candidate == NULL)
        printf("Candidate not found!\n");
    else
        printf("Candidate ID: %d | Name: %s | Votes: %d\n", candidate->candidateID, candidate->name, candidate->votes);
}

// Display election results
void displayResults(Candidate *candidateRoot) {
    printf("\n--- Election Results ---\n");
    inorderDisplay(candidateRoot);
}

// Inorder traversal of BST
void inorderDisplay(Candidate* root) {
    if (root != NULL) {
        inorderDisplay(root->left);
        printf("Candidate ID: %d | Name: %s | Votes: %d\n", root->candidateID, root->name, root->votes);
        inorderDisplay(root->right);
    }
}