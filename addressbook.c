#include<stdio.h>
#include<string.h>
#include<ctype.h>

struct contact
{
	char phone[11];
	char name[20];
	char email[20];
};
void create(struct contact *c1);

void search(struct contact *c1);

void edit(struct contact *c1);

void delete(struct contact *c1);

void list(struct contact *c1);

void save(struct contact *c1);

void load(struct contact *c1);

int search_contact(struct contact *c1);
int valid_phone(char phone[]);
int valid_name(char name[]);
int valid_email(char email[]);
int contains_ignore_case(char str[],char sub[]);

int main()
{
	int choice;
	struct contact addressbook[100]={0};

	load(addressbook);

	while(1)
	{
	printf("1.Create\n2.Search\n3.Edit\n4.Delete\n5.List\n6.Save\n7.Exit\nEnter your choice : ");
	scanf("%d",&choice);

	switch(choice)
	{
		case 1:
			create(addressbook);
			break;
		case 2:
			search(addressbook);
			break;
		case 3:
			edit(addressbook);
			break;
		case 4:
			delete(addressbook);
			break;
		case 5:
			list(addressbook);
			break;
		case 6:
			save(addressbook);
			break;
		case 7:
			save(addressbook);
			printf("Exiting.......\n");
			return 0;
		default:
			printf("inavlid choice\n");
	}
	}
}
int valid_phone(char phone[])
{
	int i;

	if(strlen(phone)!=10)
	{
		return 0;
	}
	for(i=0;phone[i]!='\0';i++)
	{
		if(phone[i]<'0' || phone[i]>'9')
		{
			return 0;
		}
	}
	return 1;
	
}
int valid_name(char name[])
{
	int i;

	for(i=0;name[i]!='\0';i++)
	{
		if(!((name[i]>='a' && name[i]<='z') ||
			(name[i]>='A' && name[i]<='Z') || 
			name[i]==' '))
		{
			return 0;
		}
	}
	return 1;
}
int valid_email(char email[])
{
	int i;
	for(i=0;email[i]!='\0';i++)
	{
		if(!(email[i]>='a' && email[i]<='z' || email[i]>='0' && email[i]<='9' || email[i]=='@' || email[i]=='.'))
		{
			return 0;
		}
	}
	return 1;
}
int contains_ignore_case(char str[], char sub[])
{
	int i,j;

	for(i=0;str[i]!='\0';i++)
	{
		for(j=0;sub[j]!='\0';j++)
		{
			if(str[i+j]=='\0')
			{
				break;
			}
			if(tolower((unsigned char)str[i+j])!=tolower((unsigned char)sub[j]))
			{
				break;
			}
		}
		if(sub[j]=='\0')
		{
			return 1;
		}
	}
	return 0;
}

void create(struct contact *c1)
{
	int N,i,j,index;

	printf("Number of student details you want to enter:");
	scanf("%d",&N);
	
	index=0;

	while(index<100 && c1[index].name[0]!='\0')
	{
		index++;
	}

	for(i=0;i<N;i++)
	{
		if(index>=100)
		{
			printf("Address book is full\n");
			break;
		}

		printf("Contact %d\n",index+1);
		
		/*phone*/
		while(1)
		{
			printf("Enter the phone number:");
			scanf("%10s",c1[index].phone);
	
			if(!valid_phone(c1[index].phone))
			{
				printf("Enter valid number\n");
				continue;
			}
			
			for(j=0;j<index;j++)
			{
				if(strcmp(c1[j].phone,c1[index].phone)==0)
				{
					printf("Duplicate phone number found! Enter again\n");
					break;
				}
			}
			if(j==index)
			{
				break;
			}
		}
		
		/*NAME*/
	
		while(1)
		{
			printf("Enter the name:");
			scanf(" %19[^\n]",c1[index].name);
	
			if(!valid_name(c1[index].name))
			{
				printf("Enter valid name\n");
				continue;
			}
			
			for(j=0;j<index;j++)
			{
				if(strcmp(c1[j].name, c1[index].name)==0)
				{
					printf("Duplicate name found! enter again\n");
					break;
				}
			}
			if(j==index)
			{
				break;
			}

		}

		/*EMAIL*/

		while(1)
		{
			printf("Enter the email:");
			scanf(" %19[^\n]",c1[index].email);

			if(!valid_email(c1[index].email))
			{
				printf("Enter valid email\n");
				continue;
			}
				
			for(j=0;j<index;j++)
			{
				if(strcmp(c1[j].email,c1[index].email)==0)
				{
						printf("Duplicate email found!, Enter again\n");
						break;
				}
			}
			if(j==index)
			{
				break;
			}
			
		}
		index++;
	}

	/*EMAIL*/

	if(index<100)
	{
		c1[index].name[0]='\0';
	}
	printf("Created contact details successfully\n");
}

void search(struct contact *c1)
{
	int choice,i,found=0;

	char search_name[20];
	char search_phone[11];
	char search_email[20];
	
	printf("\n");
	printf("1.Search by name\n");
	printf("2.Search by phone\n");
	printf("3.Search by email\n");
	printf("4.Exit\n");
	printf("Enter Choice : ");	
	scanf("%d",&choice);

	switch(choice)
	{
		case 1:
			printf("Enter name: ");
			scanf(" %19[^\n]", search_name);

			for(i=0; c1[i].name[0]!='\0';i++)
			{
				if(strstr(c1[i].name,search_name)!=NULL)
				{
					printf("%d. Name : %s | Phone : %s | email : %s\n" ,i+1,c1[i].name,c1[i].phone,c1[i].email);
					found=1;
				}
			}
			break;
		case 2:
			printf("Enter phone number : ");
			scanf("%10s", search_phone);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].phone,search_phone)==0)
				{
					printf("%d. Name : %s | Phone : %s | Email : %s\n",i+1,c1[i].name,c1[i].phone,c1[i].email);
					found=1;
				}
			}
			break;
		case 3:
			printf("Enter email : ");
			scanf("%19s", search_email);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].email,search_email)==0)
				{
					printf("%d. Name : %s | Phone : %s | Email : %s\n",i+1,c1[i].name,c1[i].phone,c1[i].email);
					found=1;
				}
			}
			break;
		case 4:
			return;

		default:
			printf("Invalid choice\n");
			return;
	}
	if(found==0)
	{
		printf("Contact not found\n");
	}
}
int search_contact(struct contact *c1)
{
	int choice;
	int i;
	int count=0;
	int match[100];
	int selected;

	char search_name[20];
	char search_phone[11];
	char search_email[20];
	
	printf("\n1.Search by name\n2.Search by Phone\n3.Search by email\nEnter choice : ");
	scanf("%d",&choice);

	switch(choice)
	{
		case 1:
			printf("Enter name: ");
			scanf(" %19[^\n]",search_name);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(contains_ignore_case(c1[i].name, search_name))
				{
					match[count]=i;
					printf("%d. %-20s | %-12s | %-25s\n",i+1,
							c1[i].name,
							c1[i].phone,
							c1[i].email);
					count++;
				}
			}
			if(count==0)
			{
				return -1;
			}
			if(count==1)
			{
				return match[0];
			}

			printf("Multiple contacts found.\n");
			printf("Enter index of the contact : ");
			scanf("%d",&selected);

			selected=selected-1;

			for(i=0;i<count;i++)
			{
				if(match[i]==selected)
				{
					return selected;
				}
			}
			printf("Invalid index\n");
			return -1;

		case 2:
			printf("Enter Phone: ");
			scanf("%10s",search_phone);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].phone, search_phone)==0)
				{
					return i;
				}
			}
			return -1;
		case 3:
			printf("Enter email : ");
			scanf("%19s",search_email);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].email,search_email)==0)
				{
					return i;
				}
			}
			return -1;
		default:
			printf("Invalid choice\n");
			return -1;
	}
}

void edit(struct contact *c1)
{
	int choice,j,valid,index;
	char new_name[20];
	char new_phone[11];
	char new_email[20];

	index=search_contact(c1);

	if(index==-1)
	{
		printf("Contact not found\n");
		return;
	}
	printf("\nContact found\n");
	printf("Name : %s\n",c1[index].name);
	printf("Phone : %s\n",c1[index].phone);
	printf("Email : %s\n",c1[index].email);

	printf("Edit\n1.Name\n2.Phone\n3.Email\nEnter choice:");
	scanf("%d",&choice);
	
	switch(choice)
	{
		case 1:
			do
			{
				valid=1;
			printf("Enter new name:");
			scanf(" %19[^\n]",new_name);
			
			if(!valid_name(new_name))
			{
				printf("Invalid name\n");
				valid=0;
				continue;
			}

			for(j=0;j<100 && c1[j].name[0]!='\0';j++)
			{
				if(j!=index && strcmp(c1[j].name,new_name)==0)
				{
					printf("Duplicate name found! Enter again\n");
					valid=0;
					break;
				}
			}
			}while(valid==0);
			strcpy(c1[index].name,new_name);
			printf("Name updated succesfully\n");
			break;
		case 2:
			do
			{
				valid=1;

				printf("Enter new phone:");
				scanf("%10s",new_phone);

				if(!valid_phone(new_phone))
				{
					printf("Invalid phone\n");
					valid=0;
					continue;
				}
				for(j=0;j<100 && c1[j].name[0]!='\0';j++)
				{
					if(j!=index && strcmp(c1[j].phone,new_phone)==0)
					{
						printf("Duplicate phone number found! Enter again\n");
						valid=0;
						break;
					}
				}
			}while(valid==0);

			strcpy(c1[index].phone,new_phone);
			printf("Phone updated successfully\n");
			break;
		case 3:
			do
			{
				valid=1;
				
				printf("Enter new email\n");
				scanf(" %19[^\n]",new_email);

				if(!valid_email(new_email))
				{
					printf("Invalid email\n");
					valid=0;
					continue;
				}

				for(j=0;j<100 && c1[j].name[0]!='\0';j++)
				{
					if(j!=index && strcmp(c1[j].email,new_email)==0)
					{
						printf("Duplicate email found! Enter again\n");
						valid=0;
						break;
					}
				}
			}while(valid==0);

			strcpy(c1[index].email,new_email);
			printf("Email updated successfully\n");

			break;
		default:
			printf("Invalid choice\n");
			return;
	}

}
void delete(struct contact *c1)
{
	int choice;
	int index=-1;
	int count=0;
	int match[100];
	int i;
	int selected;

	char search_name[20];
	char search_phone[11];
	char search_email[20];

	printf("\n");
	printf("Delete by:\n");
	printf("1.Name\n");
	printf("2.Phone\n");
	printf("3.Email\n");
	printf("Enter choice : ");
	scanf("%d",&choice);

	switch(choice)
	{
		case 1:
			printf("Enter name or substring : ");
			scanf(" %19[^\n]",search_name);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(contains_ignore_case(c1[i].name,search_name))
				{
					match[count]=i;
					printf("%d Name : %s | Phone : %s | Email : %s\n",i+1,c1[i].name,c1[i].phone,c1[i].email);
					count++;
				}
			}
			if(count==0)
			{
				printf("Contact not found\n");
				return;
			}
			if(count==1)
			{
				index=match[0];
			}
			else
			{
				printf("\n Multiple Contacts Found.\n");
				printf("Enter index of contact to delete : ");
				scanf("%d",&selected);
				
				index=selected-1;

				for(i=0;i<count;i++)
				{
					if(match[i]==index)
					{
						break;
					}
				}


				if(i==count)
				{
					printf("Invalid index\n");
					return;
				}
			}
			break;
		case 2:
			printf("Enter phone : ");
			scanf("%10s",search_phone);

			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].phone,search_phone)==0)
				{
					index=i;
					break;
				}
			}
			if(index == -1)
			{
				printf("Contact not found\n");
				return;
			}
			break;
		case 3:
			printf("Enter email : ");
			scanf("%19s",search_email);
			for(i=0;c1[i].name[0]!='\0';i++)
			{
				if(strcmp(c1[i].email,search_email)==0)
				{
					index=i;
					break;
				}
			}
			if(index==-1)
			{
				printf("Conact not found\n");
				return;
			}
			break;
		default:
			printf("Invalid choice\n");
			return;
	}
	printf("\nContact selected for deletion:\n");

	printf("%d. %-20s | %-12s | %-25s\n",index+1,c1[index].name,c1[index].phone,c1[index].email);

	for(i=index;i<99;i++)
	{
		c1[i]=c1[i+1];
		if(c1[i].name[0]=='\0')
		{
			break;
		}
	}

	c1[99].name[0]='\0';
	c1[99].phone[0]='\0';
	c1[99].email[0]='\0';
	printf("Contact deleted successfully\n");

}
void list(struct contact *c1)
{
	int i;
	int found=0;

	printf("\n");
	printf("==================================================================\n");
	printf("                           ADDRESS BOOK\n");
	printf("==================================================================\n");
	printf("%-6s %-20s %-12s %-25s\n","S.No","name","Phone","Email");
	printf("------------------------------------------------------------------\n");
	
	for(i=0;c1[i].name[0]!='\0';i++)
	{
		printf("%-6d  %-20s  %-12s  %-25s\n",i+1,c1[i].name,c1[i].phone,c1[i].email);
		found++;
	}
	if(found==0)
	{
		printf("Address book is empty\n");
	}
	printf("------------------------------------------------------------------\n");
	printf("Total contacts :%d\n",found);
	printf("==================================================================\n");
	printf("\n");
}
void save(struct contact *c1)
{
	FILE *fp;
	int i;

	fp=fopen("addressbook.dat","wb");

	if(fp==NULL)
	{
		printf("File opening failed\n");
		return;
	}
	for(i=0;c1[i].name[0]!='\0';i++)
	{
		fwrite(&c1[i],sizeof(struct contact),1,fp);
	}
	fclose(fp);
	printf("Contacts saved successfully\n");
}
void load(struct contact *c1)
{
	FILE *fp;
	int i=0;

	fp=fopen("addressbook.dat","rb");
	if(fp==NULL)
	{
		return;
	}
	while(i<100 && fread(&c1[i],sizeof(struct contact),1,fp)==1)
	{
		i++;
	}
	fclose(fp);
}
