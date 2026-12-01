#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct cards
{
	int suit; //Clubs,Diamonds,Hearts,Spades
	int rank; //7,8,9,10,J,Q,K,A
}cards;

int main (void)
{
	struct cards card[32];
	struct cards card_t;
	struct cards hand[4][8]; //The four players and the 8 cards they each receive

	int x,y,s,r,c_slot,player,t_choice,t_suit;

	char suits[4][10]={"CLUBS","DIAMONDS","HEARTS","SPADES"};
	char ranks[8][3]={"7","8","9","10","J","K","Q","A"};

	for (s=0;s<4;s++)
	{
		for (r=0;r<8;r++)
		{
			card[s*8+r].suit = s;
			card[s*8+r].rank = r;
		}
	}

	srand(time(NULL)); //To ensure that the cards are arranged differently each time, rather than being set up in the same pattern during every execution

	for (x=0;x<=31;x++) //Shuffle
	{
		y=rand()%32;
		card_t = card[x];
		card[x] = card[y];
		card[y] = card_t;
	}

	for (c_slot=0;c_slot<8;c_slot++) //Dealing 32 cards to the four players
	{
		for(player=0;player<4;player++)
		{
			hand[player][c_slot]=card[c_slot*4+player];
		}
	}

	for(player=0;player<4;player++) //Displaying the 8 cards received by each player
	{
		printf("\n\t\t\t****** PLAYER %d ******\n",player+1);
		printf("\n");
		for(c_slot=0;c_slot<8;c_slot++)
		{
			printf("\t%d CARD IS --->   %s OF %s\n",c_slot+1,ranks[hand[player][c_slot].rank],suits[hand[player][c_slot].suit]);
		}
		printf("\n\n");
	}
	do //Selected the trump suit
	{
		printf("\n\t\t****** SELECT TRUMP SUIT ******\n\n");
		printf("\t[1] --> CLUBS\n");
		printf("\t[2] --> DISMONDS\n");
		printf("\t[3] --> HEARTS\n");
		printf("\t[4] --> SPADES\n\n");
		printf("\tENTER THE CHOICE [1-4] : ");
		scanf("%d",&t_choice);
		printf("\n\n");

		if (t_choice < 1 || t_choice > 4)//Identify the invalid choice
		{
			printf("\t\t>>>>> YOUR CHOICE IS INVALID !!! <<<<<\n\n\n");
		}

	}while (t_choice < 1 || t_choice > 4);//Print the trump suit

	t_suit = t_choice - 1;
	printf("\t\t---->>* SELECTED TRUPM SUIT IS : %s *<<----\n\n\n",suits[t_suit]);
	

	return 0;
}

