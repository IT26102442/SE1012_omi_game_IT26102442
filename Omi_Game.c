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
	struct cards table[4];  

	int x,y,s,r,p,c,i,c_slot,player,t_choice,t_suit,l_player,l_suit,c_choose,has_l_suit,v_move,p_turn,b_choosen,win_player,best_rank,t_played,round,max_tricks,overall_winner;

	char suits[4][10]={"CLUBS","DIAMONDS","HEARTS","SPADES"};
	char ranks[8][3]={"7","8","9","10","J","Q","K","A"};
	int used[4][8]={0};
	int won_tricks[4]={0};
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

	/*for(player=0;player<4;player++) //Displaying the 8 cards received by each player
	{
		printf("\n\t\t\t****** PLAYER %d ******\n",player+1);
		printf("\n");
		for(c_slot=0;c_slot<8;c_slot++)
		{
			printf("\t%d CARD IS --->   %s OF %s\n",c_slot+1,ranks[hand[player][c_slot].rank],suits[hand[player][c_slot].suit]);
		}
		printf("\n\n");
	{*/

	do //Selected the trump suit
	{
		printf("\n\t\t****** SELECT TRUMP SUIT ******\n\n");
		printf("\t[1] --> CLUBS\n");
		printf("\t[2] --> DIAMONDS\n");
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
	printf("\t\t---->>* SELECTED TRUMP SUIT IS : %s *<<----\n\n\n",suits[t_suit]);

	printf("\t\tTHIS IS YOUR CARDS \n\n"); //Display player 1 cards only
	printf("\t**[THIS ROUND TRUMP SUIT IS : %s]**\n\n ",suits[t_suit]); //Display the trump suit in the round
	

	for (c_slot = 0; c_slot < 8; c_slot++) 
	{
		r = hand[0][c_slot].rank;
		s = hand[0][c_slot].suit;

		printf("\t%d. %s OF %s",c_slot + 1, ranks[r], suits[s]);

		if (s == t_suit)//Highlight trump suit among the cards
		{
			printf(" <--- [TRUMP]");
		}
		printf("\n");
	}
	printf("\n\n");

	for (round = 0; round < 8; round++)//Continue the 8 rounds
	{
		printf("\n\n\t\t\t==========> ROUND %d <========== \n\n\n",round + 1);
	

	for(p_turn = 0; p_turn < 4; p_turn++)
	{
		p = (l_player + p_turn) % 4;
		if (p  == 0)
		{
			v_move = 0;
	
	do
	{
	printf("\t=> CHOOSE A CARD NUMBER TO PLAY [1-8]: ");//Give access to player for choosing a card to playing
	scanf("%d",&c_choose);

	has_l_suit = 0;//Checking whether the card 'player 1' selected is valid for use in the current round

	if (l_suit =  -1)
	{
		for (c_slot=0; c_slot<8; c_slot++)
		{
			if (used[0][c_slot] == 0 && hand[0][c_slot].suit == l_suit)
			{
				has_l_suit = 1;
				break;
			}
		}
	}

	if (c_choose < 1 || c_choose > 8 || used[0][c_choose -1] == 1)
	{
		printf("\n\n\t\t :) INVALID OR ALREADY PLAYED CARD !!!\n\n");
	}
	else if (has_l_suit == 1 && hand[0][c_choose-1].suit != l_suit)
	{
		printf("\n\tYOU HAVE A %s CARD! YOU MUST USE THE LEAD SUIT (%s).",suits[l_suit], suits[l_suit]);
	}
	else
	{
		
		used[0][c_choose-1]=1;
		table[0] = hand[0][c_choose-1];
		if (l_suit == -1)
		{
			l_suit = table[0].suit;
		}

			printf("\n\n\t====* YOU CHOOSE: %s OF %s *====\n\n", ranks[table[0].rank], suits[table[0].suit]);

			v_move = 1;
	}
		}while (v_move == 0);

		}
		else //Display the Other 3 players cards 
        {
            	b_choosen = -1;

            if (l_suit != -1)
            {
                for (c = 0; c < 8; c++)
                {
                    if (used[p][c] == 0 && hand[p][c].suit == l_suit)
                    {
                        b_choosen = c;
                        break;
                    }
                }
            }

            if (b_choosen == -1)
            {
                for (c = 0; c < 8; c++)
                {
                    if (used[p][c] == 0)
                    {
                        b_choosen = c;
                        break;
                    }
                }
            }

            if (b_choosen != -1)
            {
                used[p][b_choosen] = 1;
                table[p] = hand[p][b_choosen];
                if (l_suit == -1)
                {
                    l_suit = table[p].suit;
                }
                printf("\t==> PLAYER %d PLAYS: %s OF %s\n",p + 1, ranks[table[p].rank], suits[table[p].suit]);
            }
        }
	}
	//Deside the winner of Round 
	win_player = -1;
	best_rank = -1;
	t_played = 0;
	
	for (p = 0; p < 4; p++)
	{
		if(table[p].suit == t_suit)
		{
			t_played = 1;
			if (table[p].rank > best_rank)
			{
				best_rank = table[p].rank;
				win_player = p;
			}
		}
	}

	if (!t_played)
	{
		for (p = 0; p < 4; p++)
		{
			if (table[p].suit == l_suit)
			{
				if (table[p].rank > best_rank)
				{
					best_rank = table[p].rank;
					win_player = p;
				}
			}
		}
	}

	if (win_player != -1)
	{
		printf ("\n\n\t\t**********==> PLAYER %d WINS THIS ROUND <==**********\n\n",win_player + 1);
		won_tricks[win_player]++;
		l_player = win_player;
	}
	l_suit = -1;
	}

	max_tricks = -1;//Deside the final winner of the OMI Game
	overall_winner = 0;

	printf("\n\n\t\t\tGAME OVER\n\n");
	for(i=0; i < 4; i++)
	{
		printf("\t\tPLAYER %d : %d TRICKS WON\n",i + 1,won_tricks[i]);
		if(won_tricks[i] > max_tricks)
		{
			max_tricks = won_tricks[i];
			overall_winner = i;
		}
	}

	printf("\n\n\t\t\t>>>>>>>> OVERALL WINNER: PLAYER %d (WITH %d TRICKS) <<<<<<<<\n\n",overall_winner +1,max_tricks);
	printf("\t*****====================================================================================*****\n\n");
	return 0;
}

