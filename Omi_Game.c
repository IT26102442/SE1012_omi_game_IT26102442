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
	int x,y,i,j;
	char suits[4][10]={"CLUBS","DIAMONDS","HEARTS","SPADES"};
	char ranks[8][3]={"7","8","9","10","J","K","Q","A"};

	for (i=0;i<4;i++)
	{
		for (j=0;j<8;j++)
		{
			card[i*8+j].suit = i;
			card[i*8+j].rank = j;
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

	for (x=0;x<=31;x++)
	{
		printf("%2d: %s of %s\n", x+1, ranks[card[x].rank],suits[card[x].suit]);
	}
	return 0;
}

