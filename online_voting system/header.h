#ifndef HEADER_H
#define HEADER_H

// ---------------- STRUCTURES ----------------

// Voter structure (Linear Data Structure: Linked List)
typedef struct Voter {
    int voterID;
    char name[50];
    int hasVoted;
    struct Voter* next;
} Voter;

// Candidate structure (Non-Linear Data Structure: BST)
typedef struct Candidate {
    int candidateID;
    char name[50];
    int votes;
    struct Candidate* left;
    struct Candidate* right;
} Candidate;

Voter* registerVoter(Voter *voterHead);
Candidate* registerCandidate(Candidate *candidateRoot);
void castVote(Voter *voterHead, Candidate *candidateRoot);
void searchVoter(Voter *voterHead);
void searchCandidate(Candidate *candidateRoot);
void displayResults(Candidate *candidateRoot);
Candidate* insertCandidate(Candidate* root, int id, char* name);
Candidate* searchCandidateByID(Candidate* root, int id);
void inorderDisplay(Candidate* root);

#endif