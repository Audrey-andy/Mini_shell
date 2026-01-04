/*
** Universite d'Artois, 2025
** mysh
** File description:
** prototypes
*/

#ifndef MYSH_H_
    #define MYSH_H_
    #define DEF "/bin:/usr/local/bin:/usr/bin:/bin:/usr/local/sbin:/usr/sbin"

    #include <stddef.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include <string.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <sys/ipc.h>
    #include <sys/shm.h>
    #include <sys/sem.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <sys/stat.h>
    #include <fcntl.h>
    #include <dirent.h>
    #include <fnmatch.h>
    #include <signal.h>

    #define INEXISTING_FILE ": No such file or directory.\n"
    #define ACCESS_DENIED "Permission denied.\n"

typedef struct list {
    char *str;
    struct list *next;
}list_t;

typedef struct job {
    int job_id;
    pid_t pid;
    char *command;
    int status;  
    struct job *next;
} job_t;

typedef struct local_var {
    char *name;
    char *value;
    struct local_var *next;
} local_var_t;

#define SHM_SIZE 8192
#define MAX_ENV_VARS 100

typedef struct shared_env {
    int nb_shells;           
    int nb_vars;             
    char data[SHM_SIZE];     
} shared_env_t;

typedef struct file_data {
    int fd;
    int fd_dup;
    int fd2;
    char *str;
    int fdpipe[2];
    int fd_dup1;
    int fd_dup2;
    int cpid;
    int status;
    int previous;
    int is_done;
    int j;
    int last_status;        
    int last_pid;           
    char *last_cmd; 
    job_t *jobs;           
    int next_job_id;
    local_var_t *local_vars;    
    int shmid;                   
    int semid;                   
    shared_env_t *shared_env;
}data;

extern pid_t g_current_child;
extern int g_in_command;

int getenv_variable(char *var, char **env);

char *clean_str(char *str);

void replace(char *c);

char *put_spaces(char *str);

list_t *my_unsetenv(char **command, list_t *mod_env);

list_t *my_setenv(char **command, list_t *mod_env);

char *my_oldpwd(void);

char **split_cmd(char *str, char *delim);

int is_dir(char *name);

int signal_handling(int wstatus);

list_t *update_my_env(list_t *mod_env, char *pwd);

char *check_path(char **command, list_t *mod_env);

list_t *my_env(char **env);

list_t *create_list(void);

list_t *insert_in_tail(char *string, list_t *list);

void print_list(list_t *list);

void free_list(list_t *list);

void print_arg(char **argv);

char *my_strdup(char const *src);

char *my_strcpy(char *dest, char const *src);

char *my_strcat(char *dest, char const *src);

char *my_strstr(char *haystack, char *needle);

int is_builtin(char *input);

int count_args(char **command);

void my_exit_builtin(list_t *mod_env);

void execute_builtins(char **command, list_t **mod_env, data *d);

int my_strcmp(char const *s1, char const *s2);

int my_strncmp(char const *s1, char const *s2, int n);

char **decompose_path(char *src, char *delim);

char *exec_without_path(char **new_path, char **command);

void get_binary_path(char **command, char **env, data *d);

char **decompose(char *str, char *delim);

int execute(char **command, char **env, data *d);

int count_space(char *str);

void free_array(char **array);

void my_putchar(char c);

int my_strlen(char const *str);

void my_putstr(char *str, int fd);

char *my_pwd(void);

char *get_var(char *value, list_t *list);

void setenv_builtin_new(char **command, data *d);

void unsetenv_builtin_new(char **command, data *d);

list_t *update_env(list_t *mod_env, char *var, char *value);

list_t *cd_builtin(char **command, list_t *mod_env, data *d);

int simple_redirection(char *line, char **env, data *d, list_t *mod_env);

void data_analysis(char **command, list_t *mod_env, char *line, char **env, data *d);

int pipeline(char *splited, char **env, list_t *mod_env, data *d);

int count_pipe(char *str);

char **split_pipe(char *str, char *delim);

char *clean(char *str);

int pipe_error(int fd[2]);

void status_builtin(data *d);

int handle_conditional(char *line, char **env, list_t *mod_env, data *d);

char **expand_wildcards(char **command);

int has_wildcard(char *str);

int match_pattern(char *pattern, char *str);

char **get_matching_files(char *pattern);

char *my_strncpy(char *dest, char const *src, int n);

void setup_signals(void);

void sigint_handler(int sig);

void sigtstp_handler(int sig);

void restore_signals(void);

job_t *create_job(int job_id, pid_t pid, char *command, int status);

void add_job(data *d, pid_t pid, char *command, int status);

void remove_job(data *d, int job_id);

job_t *get_job_by_id(data *d, int job_id);

job_t *get_last_job(data *d);

void check_background_jobs(data *d);

void print_jobs(data *d);

int execute_background(char **command, char **env, data *d);

int has_background_char(char *line);

char *remove_background_char(char *line);

void myjobs_builtin(data *d);

void myfg_builtin(char **command, data *d);

void mybg_builtin(char **command, data *d);

local_var_t *create_local_var(char *name, char *value);

void add_local_var(data *d, char *name, char *value);

char *get_local_var(data *d, char *name);

void remove_local_var(data *d, char *name);

void print_local_vars(data *d);

int init_shared_env(data *d);

void cleanup_shared_env(data *d);

void set_shared_var(data *d, char *name, char *value);

char *get_shared_var(data *d, char *name);

void remove_shared_var(data *d, char *name);

void print_shared_vars(data *d);

void sem_wait_read(int semid);

void sem_signal_read(int semid);

void sem_wait_write(int semid);

void sem_signal_write(int semid);

char *expand_variables(char *str, data *d);

void set_builtin(char **command, data *d);

void unset_builtin(char **command, data *d);

int handle_stderr_redirection(char *line, char **env, data *d);

int handle_combined_redirection(char *line, char **env, data *d);

#endif
