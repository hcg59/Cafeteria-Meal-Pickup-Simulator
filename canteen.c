#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define dish_name_len 64                            /*用于中文菜名数组的元素数量*/
#define max_order 100                               /*用于订单队列的最大数量*/
#define max_tray 2


// 菜品节点
typedef struct menunode{
    int dish_number;
    char dish_name_1[dish_name_len];
    struct menunode *next;
}menunode;


// 订单号和下单菜名
typedef struct{
    int order_id;
    char dish_name_2[dish_name_len];
}order;

// 订单队列
typedef struct{
    order data[max_order];
    int front;
    int rear;
    int count;//查看订单数量
}orderqueue;


// 空托盘栈
typedef struct{
    int data[max_tray];
    int top;
}traystack;

int tray_in_use[3]={0};          /*记录托盘是否被调用，有效的是下标为1和2的，1表示已领用，0表示空闲状态*/


/*------------------------------------------单链表：菜单操作-------------------------------------*/


// 按编号查找菜品，并且返回指针
menunode *find_menu(menunode *head,int num){
    menunode *p=head->next;
    while(p!=NULL){
        if(p->dish_number==num){
            return p;
        }
        p=p->next;
    }
    return NULL;
}

// 创建单链表头节点
menunode * create_menu(){
    menunode *p=(menunode *)malloc(sizeof(menunode));
    p->dish_number=0;
    strcpy(p->dish_name_1,"无");
    p->next=NULL;
    return p;
}

//向单链表中添加新菜品节点 
int add_new_dish(menunode *head,int num,char *name){
    if(find_menu(head,num)!=NULL){
        printf("菜品编号重复，拒绝新增\n");
        return 0;
    }
    menunode *p=(menunode *)malloc(sizeof(menunode));
    if(p==NULL){
        return 0;
    }
    p->next=head->next;
    p->dish_number=num;
    strcpy(p->dish_name_1,name);
    head->next=p;
    return 1;
}

// 删除菜品节点
int delete_dish(int num,menunode *head){
    menunode *p=head;
    while(p->next!=NULL && p->next->dish_number!=num){
        p=p->next;
    }

    if(p->next==NULL){
        printf("未找到该菜品，删除失败\n");
        return 0;
    }

    menunode *q=p->next;
    p->next=q->next;
    free(q);
    q=NULL;
    return 1;
}


// 修改菜品节点
int modify_menu(int num,char *name,menunode *head){
    menunode *p=find_menu(head,num);
    if(p==NULL){
        printf("未找到该菜品，修改失败\n");
        return 0;
    }
    strcpy(p->dish_name_1,name);
    return 1;
}

// 遍历显示菜单
void traverse_menu(menunode *head){
    menunode *p=head->next;
    if(p==NULL){
        printf("菜单为空\n");
        return ;
    }
    while(p!=NULL){
        printf("%d %s\n",p->dish_number,p->dish_name_1);
        p=p->next;
    }
}

// 释放链表菜单
void free_menu(menunode *head){
    menunode *p=head;
    while(p!=NULL){
        menunode *next=p->next;
        free(p);
        p=next;
    }
}

/*--------------------------------------------队列：订单操作--------------------------------------*/

// 创建订单队列
orderqueue *create_queue(){
    orderqueue *p=(orderqueue *)malloc(sizeof(orderqueue));
    p->front=0;
    p->rear=0;
    p->count=0;
    return p;
}

// 点餐入队
int enqueue(int num,char *name,orderqueue *p){
    if(p->count==max_order){
        printf("订单队列已满，无法点餐\n");
        return 0;
    }
    p->data[p->rear].order_id=num;
    strcpy(p->data[p->rear].dish_name_2,name);
    p->rear=(p->rear+1)%max_order;
    p->count++;
    return 1;
}

// 出餐出队
int dequeue(orderqueue *p,order *out){
    if(p->count==0){
        return 0;
    }
    *out=p->data[p->front];                     /*用out将出餐信息带出来*/
    p->front=(p->front+1)%max_order;
    p->count--;
    return 1;
}

// 查看队首
void find_front(orderqueue *p){
    if(p->count==0){
        printf("没有等待订单\n");
        return ;
    }
    printf("队首订单：订单号 %d，菜名 %s\n",p->data[p->front].order_id,p->data[p->front].dish_name_2);
}

// 按顺序显示订单
void traverse_queue(orderqueue *p){
    if(p->count==0){
        printf("没有等待订单\n");
        return ;
    }
    int k=p->front;
    for(int i=0;i<p->count;i++){
        printf("订单号 %d，菜名 %s\n",
                p->data[k].order_id,
                p->data[k].dish_name_2);
                k=(k+1)%max_order;
    }
}



/*-------------------------------------------栈：托盘调用-------------------------------------------*/

// 创建栈
traystack *create_stack(){
    traystack *p=(traystack *)malloc(sizeof(traystack));
    p->data[0]=1;
    p->data[1]=2;
    p->top=1;
    return p;
}

// 判断栈空
int traystack_empty(traystack *p){
    if(p->top==-1){
        return 1;
    }
    return 0;
}

// 压栈归还托盘
int push_stack(int id,traystack *p){
    if(p->top >= max_tray-1){
        printf("托盘栈已满，无法压入\n");
        return 0;
    }
    p->top++;
    p->data[p->top]=id;
    tray_in_use[id]=0;
    return 1;
}

// 出栈拿出托盘
int pop_stack(int *id,traystack *p){
    if(traystack_empty(p)){
        return 0;
    }
    *id=p->data[p->top];
    tray_in_use[*id]=1;
    p->top--;
    return 1;
}

// 获取栈顶元素
int get_top(traystack *p){
    if(traystack_empty(p)){
        return -1;
    }
    int id=p->data[p->top];
    return id;
}

// 当前空托盘数量 
int emptytray_count(traystack *p){
    return p->top+1;
}

/*------------------------------业务函数：菜品管理，点餐，发餐，归还，查看-----------------------------*/


// 点餐
void order_dish(menunode *head,orderqueue *p,int *next_id){
    int num;

    traverse_menu(head);
    
    printf("请输入你要点的餐的编号：\n");

    if(scanf("%d",&num)!=1){
        printf("输入无效，点餐失败\n");
        while(getchar()!='\n');
        return ;
    }

    menunode *d=find_menu(head,num);

    if(d==NULL){
        printf("无效菜品编号，点餐失败\n");
        return ;
    }

    if(p->count >= max_order){
        printf("订单队列已满，点餐失败\n");
        return ;
    }

    enqueue(*next_id,d->dish_name_1,p);
     
    printf("点餐成功,订单号 %d，菜名：%s\n",*next_id,d->dish_name_1);
    
    (*next_id)++;

}

// 发餐
void deliver_dish(orderqueue *p,traystack *q){
    if(p->count==0){
        printf("没有等待订单\n");
        return ;
    }

    if(q->top==-1){
        printf("没有空托盘，队首订单继续保持\n");
        return ;
    }

    order out;
    dequeue(p,&out);

    int tray_id;
    pop_stack(&tray_id,q);

    printf("发餐成功：订单号 %d，菜名 %s，托盘号 %d\n",out.order_id,out.dish_name_2,tray_id);
}

// 归还
void return_tray(traystack *p){
    int id;
    printf("请输入你要归还的盘子的编号：\n");

    if(scanf("%d",&id)!=1){
        printf("输入错误，归还失败\n");
        while(getchar()!='\n');
        return ;
    }

    if(id<1 || id>max_tray){
        printf("输入的盘子编号无效,归还失败\n");
        return ;
    }

    if(tray_in_use[id]==0){
        printf("该盘子未被领用或已归还，不能重复归还\n");
        return ;
    }

    if(p->top >= max_tray-1){
        printf("托盘栈已满，无法归还\n");
        return ;
    }

    push_stack(id,p);

    printf("归还托盘 %d 成功\n",id);
}

// 查看
void check(orderqueue *p,traystack *q){
    printf("------当前状态------\n");

    traverse_queue(p);

    int tray_number=emptytray_count(q);

    if(tray_number>0){
        int tray_id=get_top(q);
        printf("当前空托盘数量 %d，托盘栈的栈顶托盘编号 %d\n",tray_number,tray_id);
    }else{
        printf("托盘栈为空，无可用托盘\n");
    }

}

// 菜品管理
void manage_dishes(menunode *head){
    int choice;

    while(1){
        printf("\n------菜品管理------\n");
        printf("1 显示全部菜品\n");
        printf("2 按编号查找\n");
        printf("3 新增菜品\n");
        printf("4 修改菜名\n");
        printf("5 删除菜品\n");
        printf("0 返回主菜单\n");
        printf("请选择：\n");
        scanf("%d",&choice);

        if(choice==0)break;

        else if(choice==1){
            traverse_menu(head);
        }
        else if(choice==2){
            int num;
            printf("请输入编号：\n");
            scanf("%d",&num);
            menunode *p=find_menu(head,num);
            if(p==NULL){
                printf("未找到该菜品\n");
            }else{
                printf("%d %s\n",num,p->dish_name_1);
            }
        } 
        else if(choice==3){
            char name[dish_name_len];
            int dish_id;
            printf("请输入新菜品的编号和名字：\n");
            scanf("%d %s",&dish_id,name);
            add_new_dish(head,dish_id,name);
        }
        else if(choice==4){
            char name[dish_name_len];
            int id;
            printf("请输入你要修改的菜品编号以及改后的菜名：\n");
            scanf("%d %s",&id,name);
            modify_menu(id,name,head);
        }
        else if(choice==5){
            printf("请输入你要删除的菜品的编号：\n");
            int id;
            scanf("%d",&id);
            delete_dish(id,head);
        }else{
            printf("无效选择\n");
        }
    }
}



/*-------------------------------------------主函数：主菜单------------------------------------------*/

int main(){
    menunode *head=create_menu();
    add_new_dish(head,103,"清炒青菜");
    add_new_dish(head,102,"土豆烧鸡");
    add_new_dish(head,101,"番茄炒蛋");


    orderqueue *q=create_queue();
    traystack *s=create_stack();

    int next_order_id=1;
    int choice;

    while(1){
        printf("\n------食堂取餐模拟器------\n");
        printf("1 菜品管理   2 顾客点餐   3 窗口发餐\n");
        printf("4 归还托盘   5 查看状态   0 退出程序\n");
        printf("请选择：\n");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                manage_dishes(head);
                break;
            case 2:
                order_dish(head,q,&next_order_id);
                break;
            case 3:
                deliver_dish(q,s);
                break;
            case 4:
                return_tray(s);
                break;
            case 5:
                check(q,s);
                break;
            case 0:
                free(q);
                free(s);
                q=NULL;
                s=NULL;
                free_menu(head);
                head=NULL;
                printf("程序已退出\n");
                return 0;
            default:
                printf("无效选择\n");
        }
    }
}