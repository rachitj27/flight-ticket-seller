// Rachit Jain
// EECS 10 Lab 4
// 11/19/2025

#include <stdio.h>
#include <string.h>

int assignSeat(int occs[], int start, int end) {
	for (int i = start; i <= end; i++) {
		if (occs[i] == 0) {
			return i;       // seat found
		}
	}
	return -1;              // none available
}

int main() {
	// arrays to store passenger info per seat
	char firstNames[12][20] = {0};
	char lastNames[12][20] = {0};
	int occs[12] = {0};          // 0 = empty; 1/2/3 = occup & occupation

	int seatCount = 0;           // total seats taken

	while (1) {
		if (seatCount == 12) {
			printf("\nAll seats are full. Exiting program...\n");
			break;
		}

		char first[20], last[20];
		int occ;

		printf("\nEnter first name (or q to quit): ");
		scanf("%19s", first);
		if (strcmp(first, "q") == 0) break;

		printf("Enter last name: ");
		scanf("%19s", last);

		printf("Enter occupation (1=student, 2=staff, 3=faculty): ");
		scanf("%d", &occ);

		int seat = -1;
		int start, end;

		// Determine seating section
		if (occ == 1) {            // students b economy
			start = 8;
			end = 11;
		} else if (occ == 2) {     // staff b business
			start = 4;
			end = 7;
		} else {                   // faculty b first
			start = 0;
			end = 3;
		}

		// Try preferred section
		seat = assignSeat(occs, start, end);

		// If full, offer another section
		if (seat == -1) {
			printf("Your class section is full. Accept another section? (y/n): ");
			char c;
			scanf(" %c", &c);
			if (c == 'y' || c == 'Y') {
				seat = assignSeat(occs, 0, 11);
			} else {
				printf("We are booked.\n");
				continue;
			}
		}

		if (seat == -1) {
			printf("We are fully booked.\n");
			break;
		}

		// Store info in arrays
		strcpy(firstNames[seat], first);
		strcpy(lastNames[seat], last);
		occs[seat] = occ;

		// Increment seat count
		seatCount++;
		if (seatCount == 12) {
			printf("\n===== BOARDING PASS =====\n");
			printf("First: %s\n", first);
			printf("Last:  %s\n", last);
			printf("Occupation: %d\n", occ);
			printf("Seat #: %d\n", seat + 1);

			if (seat <= 3) printf("Class: F (First)\n");
			else if (seat <= 7) printf("Class: B (Business)\n");
			else printf("Class: E (Economy)\n");

			printf("=========================\n");

			printf("\nAll seats are full. Exiting program...\n");
			break;
		}

		// Boarding pass
		printf("\n===== BOARDING PASS =====\n");
		printf("First: %s\n", first);
		printf("Last:  %s\n", last);
		printf("Occupation: %d\n", occ);
		printf("Seat #: %d\n", seat + 1);

		if (seat <= 3) printf("Class: F (First)\n");
		else if (seat <= 7) printf("Class: B (Business)\n");
		else printf("Class: E (Economy)\n");

		printf("=========================\n");
	}

	// Write final file in seat order
	FILE *fp = fopen("passenger.txt", "w");
	if (fp == NULL) {
		printf("Error opening file!\n");
		return 1;
	}

	for (int i = 0; i < 12; i++) {
		if (occs[i] != 0) {  // seat filled
			fprintf(fp, "seat: %d %s %s occ: %d\n",
			        i + 1, firstNames[i], lastNames[i], occs[i]);
		}
	}

	fclose(fp);

	return 0;
}
