#include<windows.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int panzi;
#define maxsize 100
//单链表——菜单
typedef struct node {
	char name[24];
	int num;
	struct node* next;
}node;
node* initial()
{
	node* head = (node*)malloc(sizeof(node));
	head->num = 0;
	strcpy_s(head->name,24,"0");
	head->next = NULL;
	return head;
}
node* findtail(node* p)
{
	node* q = p;
	while (q->next != NULL)
	{
		q = q->next;
	}
	return q;
}
void tailinsert(node** tail, int e,char a[])
{
	node* p = (node*)malloc(sizeof(node));
	p->num = e;
	strcpy_s(p->name,24, a);
	p->next = NULL;
	(*tail)->next = p;
	*tail = p;
}
void output(node* p)
{
	node* q = p->next;
	if (q == NULL)
		return;
	while (q != NULL)
	{
		printf("菜品编号：%d  菜品名称：%s", q->num, q->name);
		printf("\n");
		q = q->next;
	}
}
void deletenode(node* p, int data)
{
	node* q = p;
	int flag = 0;
	while (q ->next!= NULL)
	{
		if (q->next->num == data)
		{
			node* lid = q->next;
			q->next = lid->next;
			flag = 1;
			free(lid);
			break;
		}
		q = q->next;
	}
	if (flag == 0)
		printf("                              菜单中没有这道菜！请重新输入菜品序号！\n");
	else
		printf("                              删除成功！·^·\n");
}
//链队列——订单
typedef struct ponode
{
	int number;
	char menu[24];
	struct ponode* next;
}ponode;
typedef struct
{
	ponode* front;
	ponode* rear;
}linknode;
void initiallinknode(linknode* p)
{
	p->front = p->rear = (ponode*)malloc(sizeof(ponode));
	p->front->next = NULL;
}
int insert(linknode* p, int x, char str[])
{
	ponode* q = (ponode*)malloc(sizeof(ponode));
	if (!q)
		return 0;
	q->number = x;
	strcpy_s(q->menu,24,str);
	q->next = NULL;
	p->rear->next =q;
	p->rear = q;
	return 1;
}
int put(linknode* p, int* e, char s[])
{
	if (p->front == p->rear)
		return 0;
	ponode* q = p->front->next;
	*e = q->number;
	strcpy_s(s,24, q->menu);
	p->front->next = q->next;
	if (q == p->rear)
		p->rear = p->front;
	free(q);
	return 1;
}
//栈存空盘子
typedef struct
{
	int data[3];
	int top;
}stack;
void initialstack(stack* p)
{
	p->top = -1;
}
void insertstack(stack* p, int x)
{
	if (p->top >= maxsize - 1)
		return;
	p->top++;
	p->data[p->top] = x;
}
void pop(stack* p)
{
	if (p->top == -1)
		return;
	panzi = p->data[p->top];
	p->top--;
}
int main(void)
{
	//system("color 03");
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	node* menu = initial();
	linknode* paidui = (linknode*)malloc(sizeof(linknode));
	initiallinknode(paidui);
	stack* zhan = (stack*)malloc(sizeof(stack));
	initialstack(zhan);
	insertstack(zhan, 1);
	insertstack(zhan, 2);
	
	while (1)
	{
		system("cls");
		system("color 70");
		printf("  *\n");
		printf("*****\n");
		printf(" ***\n");
		printf("*   *\n");
		printf("                                                   食堂点餐系统\n\n\n");
		printf("                     ·1   菜品管理               ·2   顾客点餐               ·3   窗口发餐                    \n");
		printf("\n\n");
		printf("                     ·4   归还托盘               ·5   查看状态               ·6   退出程序                    \n");
		int n, order = 0;
		scanf_s("%d", &n);
		//菜品管理menu
		if (n == 1)
		{
			while (1)
			{
				system("cls");
				system("color 72");
				printf("                        =========================菜单=====================\n\n\n");
				printf("                        1 先输入新增菜品数量，然后开始输入新菜品编号和名字\n\n");
				printf("                        2 输出完整菜单\n\n");
				printf("                        3 删除指定编号的菜品\n\n");
				printf("                        0 返回主菜单\n\n");
				printf("                        请输入您要执行的操作:");
				int point;
				scanf_s("%d", &point);
				if (point == 1)
				{
					int n;
					scanf_s("%d", &n);
					node* tail = findtail(menu);
					for (int i = 0;i < n;i++)
					{
						int j;
						char f[24];
						scanf_s("%d %s", &j, f, 24);
						tailinsert(&tail, j, f);
					}
					printf("                                 菜品添加成功！\n");
				}
				else if (point == 3)
				{
					int x;
					scanf_s("%d", &x);
					deletenode(menu, x);
					
				}
				else if (point == 2)
				{
					output(menu);
				}
				else if (point == 0)
				{
					system("cls");
					break;
				}
				else
					printf("                                     请输入有效的执行操作的数字!?_?\n");
				system("pause");
			}
		}
		//顾客点餐paidui
		else if (n == 2)
		{
			while (1)
			{
				system("cls");
				system("color 79");
				printf("输入0可返回主菜单\n");
				printf("请输入您要点的菜品的编号o.o：");
				int x, flag = 0;
				char a[24];
				scanf_s("%d", &x);
				if (x == 0)
				{
					system("cls");
					break;
				}
				node* p = menu->next;
				while (p != NULL)
				{
					if (p->num == x)
					{
						flag = 1;
						strcpy_s(a, 24, p->name);
						break;
					}
					p = p->next;
				}
				if (flag == 0)
					printf("请输入正确的菜品编号！");
				else
				{
					printf("您点的%s现在开始制作！·^·\n", a);
					order++;
					printf("订单编号：%d\n", order);
					//printf("取餐盘编号：%d", panzi);
					insert(paidui, order, a);
				}
				system("pause");
			}
		}
		//窗口发餐
		else if (n == 3)
		{
			system("cls");
			if (paidui->front == paidui->rear)
			{
				printf("没有订单！\n");
			}
			else if (zhan->top==-1)
			{
				printf("没有空托盘！\n");
			}
			else
			{
				pop(zhan);
				int bianhao;
				char caiming[24];
				put(paidui, &bianhao, caiming);
				printf("订单编号：%d\n",bianhao);
				printf("菜品：%s\n", caiming);
				printf("托盘编号：%d\n", panzi);
			}
			system("pause");
		}
		//归还托盘
		else if (n == 4)
		{
			system("cls");
			printf("请输入您要归还的托盘编号：");
			int k,flag=0;
			scanf_s("%d", &k);
			if (k == 1 || k == 2)
			{
				int h = zhan->top;
				while (h > -1)
				{
					if (zhan->data[h] == k)
					{
						flag = 1;
						printf("该托盘还未使用，请输入正确的托盘编号！\n");
						break;
					}
					h--;
				}
				if (flag == 0)
				{
					printf("归还成功！\n");
					insertstack(zhan, k);
				}
			}
			else
				printf("请输入正确的托盘编号！\n");
			system("pause");
			
		}
		//查看状态
		else if (n == 5)
		{
			system("cls");
			
			if (paidui->front == paidui->rear)
				printf("当前没有订单。\n");
			else
			{
				printf("正在等待中的订单：\n");
				ponode* w = paidui->front->next;
				while (w != NULL)
				{
					
					printf("订单编号：%d\n", w->number);
					printf(" 菜品名称：%s\n", w->menu);
					w = w->next;
				}
			}
			if (zhan->top == -1)
				printf("当前没有空闲的盘子，请稍后查看。\n");
			else
			{
				int j=0;
				int r = zhan->top;
				while (r > -1)
				{
					j++;
					r--;
				}
				printf("空闲的盘子有%d个\n", j);
			}
			system("pause");
		}
		//退出程序
		else if (n == 6)
		{
			printf("                                        欢迎下次光临！");
			free(zhan);
			free(paidui);
			free(menu);
			break;
		}
		else
		{
			printf("                                        请输入正确的执行数字！");
		}
	}
	return 0;
}