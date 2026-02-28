#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <string>
#include <sstream>
#include <pthread.h>
#include <set>
#include <semaphore.h>
#include <sys/wait.h>

using namespace std;

pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
sem_t lock2;

struct mapper_internal
{
    string line;
    string *arr = nullptr;
    int arr_size = 0; // Track array size
    mapper_internal *next = nullptr;
};

struct node
{
    string word;
    node *next = nullptr;
};

struct shuffle_internal
{
    string word;
    node *words_count = nullptr;
    shuffle_internal *next = nullptr;
};

struct thread_args
{
    mapper_internal *temp;
    shuffle_internal *temp_shuffle;
};

void *mapper_thread(void *arg)
{
    mapper_internal *temp_ptr = (mapper_internal *)arg;

    pthread_mutex_lock(&lock1);

    stringstream ss(temp_ptr->line);
    string word;

    int word_count = 0;

    while (ss >> word)
    {
        word_count++;
    }

    temp_ptr->arr = new string[word_count];
    temp_ptr->arr_size = word_count;

    ss.clear();
    ss.str(temp_ptr->line);

    int index = 0;
    while (ss >> word)
    {
        temp_ptr->arr[index] = word;
        index++;
    }

    pthread_mutex_unlock(&lock1);

    pthread_exit(NULL);
}

void *shuffle_thread(void *arg)
{

    thread_args *temp_args = (thread_args *)arg;

    mapper_internal *temp_ptr = temp_args->temp;
    shuffle_internal *temp_shuffle = temp_args->temp_shuffle;

    sem_wait(&lock2); 

    while (temp_ptr != nullptr)
    {
        
        for (int i = 0; i < temp_ptr->arr_size; i++)
        {
            if (temp_ptr->arr[i] == temp_shuffle->word)
            {
                if (temp_shuffle->words_count == nullptr)
                {
                    temp_shuffle->words_count = new node();
                    temp_shuffle->words_count->word = temp_ptr->arr[i];
                    temp_shuffle->words_count->next = nullptr;
                }
                else
                {
                    node *temp = temp_shuffle->words_count;
                    while (temp->next != nullptr)
                    {
                        temp = temp->next;
                    }
                    temp->next = new node();
                    temp->next->word = temp_ptr->arr[i];
                    temp->next->next = nullptr;
                }
            }
        }

        temp_ptr = temp_ptr->next;
    }

    sem_post(&lock2); 
    pthread_exit(NULL);
}

void insert_mapper_internal(string line, mapper_internal *&head)
{
    if (head == nullptr)
    {
        head = new mapper_internal();
        head->line = line;
        head->next = nullptr;
    }
    else
    {
        mapper_internal *temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = new mapper_internal();
        temp->next->line = line;
        temp->next->next = nullptr;
    }
}

void insert_shufful_internal(string word, shuffle_internal *&head)
{
    if (head == nullptr)
    {
        head = new shuffle_internal();
        head->word = word;
    }
    else
    {
        shuffle_internal *temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = new shuffle_internal();
        temp->next->word = word;
    }
}

int main()
{
    set<string> mySet;
    int fd;
    char buffer[100];
    string receivedData;
    mapper_internal *head = nullptr;

    cout << "Reader is waiting for input...\n";

    int count = 0;

    while (true)
    {
        
        fd = open("testpipe", O_RDONLY);

        
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer));

        if (bytesRead > 0)
        {
            
            buffer[bytesRead] = '\0';

            
            receivedData = buffer;

            
            cout << "Reader received: " << receivedData << endl;

            
            if (receivedData == "exit")
            {
                break;
            }
            else
            {
                count++;
                insert_mapper_internal(receivedData, head);
            }
        }

        
        close(fd);
    }

    cout << endl;
    cout << "Mapping ..." << endl;
    cout << endl;

    pthread_t tid[count];
    mapper_internal *temp = head;

    
    for (int i = 0; i < count; i++)
    {
        if (temp == nullptr)
        {
            break;
        }

        
        pthread_create(&tid[i], NULL, mapper_thread, (void *)temp);
        temp = temp->next;
    }

    
    for (int i = 0; i < count; i++)
    {
        pthread_join(tid[i], NULL);
    }

    
    temp = head;
    while (temp != nullptr)
    {
        cout << "Node: " << temp->line << endl;
        
        for (int i = 0; i < temp->arr_size; i++)
        {
            cout << temp->arr[i] << "\t1" << endl;
            mySet.insert(temp->arr[i]);
        }
        cout << endl;
        temp = temp->next;
    }

    cout << endl;
    shuffle_internal *shuffle_head = nullptr;

    for (string element : mySet)
    {
        insert_shufful_internal(element, shuffle_head);
    }
    cout << endl;

    sem_init(&lock2, 0, 1);

    pthread_t tid_shuffle[mySet.size()];
    temp = head;
    shuffle_internal *temp_shuffle = shuffle_head;

    for (int i = 0; i < mySet.size(); i++)
    {

        thread_args *t1 = new thread_args(); // Create a new thread_args for each thread
        t1->temp = temp;
        t1->temp_shuffle = temp_shuffle;

        pthread_create(&tid_shuffle[i], NULL, shuffle_thread, (void *)t1);

        // Move temp_shuffle pointer for the next iteration
        temp_shuffle = temp_shuffle->next;
    }

    for (int i = 0; i < mySet.size(); i++)
    {
        pthread_join(tid_shuffle[i], NULL);
    }

    cout << endl;
    cout << "Shuffling..." << endl;
    cout << endl;
    temp_shuffle = shuffle_head;
    while (temp_shuffle != nullptr)
    {
        // cout << temp_shuffle->word << endl;

        node * temp_word_count = temp_shuffle->words_count;

        while (temp_word_count != nullptr)
        {
            cout << temp_word_count->word << " 1" << endl;
            temp_word_count = temp_word_count->next;
        }
        cout << endl;

        temp_shuffle = temp_shuffle->next;
    }
    cout << endl;

    cout << "reducing..." << endl;
    cout << endl;
    temp_shuffle = shuffle_head;
    // cout<<"check 1"<<endl;

    while (temp_shuffle != nullptr)
    {
        // cout<<"check 2"<<endl;
        int fd_c1[2];
        pipe(fd_c1);
        pid_t pid = fork();
        // cout<<"check 3"<<endl;

        if (pid == 0)
        {
            // cout<<"check 4"<<endl;
            int count = 0;
            // cout<<"check 5"<<endl;

            while (temp_shuffle->words_count != nullptr)
            {
                // cout<<"check 6"<<endl;
                count+=1;
                temp_shuffle->words_count = temp_shuffle->words_count->next;
            }

            close(fd_c1[0]);
            write(fd_c1[1], &count, sizeof(count));
            close(fd_c1[1]);

            // cout<<count<<endl;
            exit(0);
        }

        wait(NULL);
        close(fd_c1[1]);

        int count;
        read(fd_c1[0], &count, sizeof(count));
        close(fd_c1[0]);
        cout << temp_shuffle->word << " " << count << endl;

        temp_shuffle = temp_shuffle->next;
    }

    return 0;
}
