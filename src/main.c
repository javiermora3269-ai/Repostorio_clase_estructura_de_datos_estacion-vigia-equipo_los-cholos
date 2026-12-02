#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Se incluye la cabecera de la fase 3 para poder
// utilizar las estructuras de datos de pila y cola
#include "fase_3.h"

// M A C R O S
#define MINIMUM_CELSIUS_TEMPERATURE -273.15

/*
 * NOTA DE DEREK:
 * En este archivo, algunas funciones sirven SOLO como metodos auxiliares en ciertas secciones.
 * Todas estas funciones auxiliares tendran nombres mucho mas especificos de lo normal.
 * Ademas, todas estas auxiliares SIEMPRE comenzaran con _ (un guin bajo).
 * POR FAVOR, NO USAR LAS FUNCIONES AUXILIARES DIRECTAMENTE EN EL CODIGO DEL MAIN.
 */

// H E L P E R   F U N C T I O N S
void Input(const short int InferiorLimit, const short int SuperiorLimit, short int *_Option, const char *Question)
{
    short int Attempts = 1;
    printf("%s\n", Question);
    do
    {
        for (int i = InferiorLimit; i <= SuperiorLimit; i++) printf("| %d ", i);
        printf("|  -> ");

        scanf(" %hd", _Option);
        Attempts++;

        if ((*_Option < InferiorLimit || *_Option > SuperiorLimit) && Attempts > 3)
        {
            *_Option = InferiorLimit;
            printf("Tus intentos se han acabado. Se escogio %hd automaticamente.\n", InferiorLimit);
            return;
        }
    } while (*_Option < InferiorLimit || *_Option > SuperiorLimit);
}

void print_menu(void)
{
    printf("1: Capturar Lectura\n2: Ver Lecturas y Estadisticas\n3: Ver Registro de Eventos y Alertas"
           "\n4: Enviar Comando al Actuador\n5: Ejecutar Comandos Pendientes\n6: Deshacer Ultimo Comando\n0: Salir\n\n");
}

void print_welcoming(void)
{
    printf("---------------------------------------------------------------\n"
           "                Bienvenido a la Estaicon Vigia!\n"
           "---------------------------------------------------------------\n\n");
}

// D A T A   S T R U C T U R E S
typedef struct lecture {
    int ID;
    int time;
    double value;
} lecture;

typedef struct forward_list {
    lecture data;
    char message[50];
    struct forward_list *next;
} forward_list;

// List of Commands
enum
{
    SALIR,
    CAPTURAR_LECTURA,
    VER_LECTURAS,
    VER_REGISTRO,
    ENVIAR_COMANDO,
    EJECUTAR_COMANDOS,
    DESHACER_COMANDO
};

// M E T H O D S   F O R   F O R W A R D _ L I S T

// Esta es una funcion auxiliar para agregar elementos a la forward_list
// NO USAR DIRECTAMENTE EN EL CODIGO POR FAVOR.
void _append_new_forward_list_lecture(lecture *new_lecture, forward_list **used_list, const char *new_message)
{
    // Si la lista esta vacia, hacer esto
    if (*used_list == NULL)
    {
        *used_list = (forward_list *)malloc(sizeof(forward_list));
        if (*used_list != NULL)
        {
            (*used_list)->data = *new_lecture;
            strcpy((*used_list)->message, new_message);
            (*used_list)->next = NULL;
        }
        else printf("Oops! It has ocurred an error trying to make a new lecture.\n");
        return;
    }

    // Si tiene mas elementos, hacer esto
    forward_list *current = *used_list;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = (forward_list *)malloc(sizeof(forward_list)); // Se asigna la memoria nueva
    if (current->next != NULL)
    {
        current->next->data = *new_lecture; // Se asigna la lectura
        strcpy(current->next->message, new_message);
        current->next->next = NULL; // Se inicializa el puntero next
    }
    else printf("Oops! It has ocurred an error trying to make a new lecture.\n");
}

// Inserta las lecturas del buffer dinamico a la lista enlazada de lecturas
void insert_forward_lectures(forward_list **used_list, lecture *new_lecture, size_t lectures_size)
{
    if (new_lecture == NULL) {
        printf("Oops! An error has ocurred when registering the lectures.");
        return;
    }
    for (size_t i = 0; i < lectures_size; i++) {
        _append_new_forward_list_lecture((new_lecture + i), used_list, "");
    }
}

// Inserta las lecturas del buffer dinamico a la lista enlazada de alertas cuando pasan de cierto umbral
void insert_forward_alerts(forward_list **used_list, lecture *new_lecture, size_t lectures_size, double upper_bound, double lower_bound)
{
    if (new_lecture == NULL) {
        printf("Oops! An error has ocurred when registering the lectures.");
        return;
    }
    for (size_t i = 0; i < lectures_size; i++)
    {
        if (new_lecture[i].value > upper_bound || new_lecture[i].value < lower_bound) {
            _append_new_forward_list_lecture((new_lecture + i), used_list, "La temperatura ha sobrepasado los limites!");
        }
    }
}

// Funcion para leer todas las lecturas de la forward_list
void read_forward_lectures(forward_list **used_list)
{
    if (*used_list == NULL) {
        printf("\nNo hay lecturas registradas!\n\n");
        return;
    }
    double mean = 0, max = (*used_list)->data.value, min = (*used_list)->data.value;
    int n_lectures = 0;
    for (forward_list *current = *used_list; current != NULL; current = current->next)
    {
        printf("\n[%d] [Hora: %d] Lectura: %.2lf", current->data.ID, current->data.time, current->data.value);

        if (current->data.value > max) max = current->data.value;
        if (current->data.value < min) min = current->data.value;

        mean += current->data.value;
        n_lectures++;
    }
    mean /= n_lectures;
    printf("\n\nLectura Maxima: %.2lf | Lectura Minima: %.2lf | Promedio: %.2lf", max, min, mean);
    printf("\n\n");
}

// Funcion para leer todas las alertas generadas de la forward_list
void read_forward_alerts(forward_list **used_list)
{ // Funcion para leer todas las lecturas de la forward_list
    if (*used_list == NULL) {
        printf("\nNo hay alertas registradas!\n\n");
        return;
    }
    double mean = 0, max = (*used_list)->data.value, min = (*used_list)->data.value;
    int n_lectures = 0;
    for (forward_list *current = *used_list; current != NULL; current = current->next)
    {
        printf("\n[%d] [Hora: %d] Lectura: %.2lf | %s",
               current->data.ID, current->data.time, current->data.value, current->message);

        if (current->data.value > max) max = current->data.value;
        if (current->data.value < min) min = current->data.value;

        mean += current->data.value;
        n_lectures++;
    }
    mean /= n_lectures;
    printf("\n\nLectura Maxima: %.2lf | Lectura Minima: %.2lf | Promedio: %.2lf", max, min, mean);
    printf("\n\n");
}

void free_whole_forward(forward_list **used_list)
{ // Funcion para liberar la memoria de una completa forward_list
    if (*used_list == NULL) return;

    // Declarando variables auxiliares
    forward_list *current_forward = *used_list;
    forward_list *next_forward = current_forward->next;

    // Ciclo principal
    while (current_forward != NULL)
    {
        free(current_forward);
        current_forward = next_forward;
        if (current_forward != NULL)
        {
            next_forward = current_forward->next;
        }
    }
    *used_list = NULL;
}

// Metodos para la fase 3 (pila y cola con punteros y listas enlazadas)
void init_Queue(queue *q)
{
    if (q == NULL)
        return;
    q->front = NULL;
    q->rear = NULL;
}

void init_Stack(stack *s)
{
    if (s == NULL)
        return;
    s->top = NULL;
}

queue *create_Queue(void)
{
    queue *q = (queue *)malloc(sizeof(queue));
    if (q == NULL)
    {
        printf("Error: No se pudo asignar memoria para la cola de comandos.\n");
        return NULL;
    }
    init_Queue(q);
    return q;
}

stack *create_Stack(void)
{
    stack *s = (stack *)malloc(sizeof(stack));
    if (s == NULL)
    {
        printf("Error: No se pudo asignar memoria para la pila de deshacer.\n");
        return NULL;
    }
    init_Stack(s);
    return s;
}

int is_Queue_Empty(const queue *q)
{
    return (q == NULL || q->front == NULL);
}

int is_Stack_Empty(const stack *s)
{
    return (s == NULL || s->top == NULL);
}

void enqueue(queue *q, int ID, const char *action)
{
    if (q == NULL || action == NULL)
        return;
    comandNode *newNode = (comandNode *)malloc(sizeof(comandNode));
    if (newNode == NULL)
    {
        printf("error: No se pudo asignar memoria para el nuevo comando.\n");
        return;
    }
    newNode->ID = ID;
    strncpy(newNode->action, action, sizeof(newNode->action) - 1);
    newNode->action[sizeof(newNode->action) - 1] = '\0';
    newNode->next = NULL;

    if (q->rear == NULL)
    {
        q->front = newNode;
        q->rear = newNode;
    }
    else
    {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

void push(stack *s, int ID, const char *action)
{
    if (s == NULL || action == NULL)
        return;
    comandNode *newNode = (comandNode *)malloc(sizeof(comandNode));
    if (newNode == NULL)
    {
        printf("error: No se pudo asignar memoria para el nuevo comando.\n");
        return;
    }
    newNode->ID = ID;
    strncpy(newNode->action, action, sizeof(newNode->action) - 1);
    newNode->action[sizeof(newNode->action) - 1] = '\0';
    newNode->next = s->top;
    s->top = newNode;
}

void execute_command(queue *q, stack *s)
{
    if (is_Queue_Empty(q) || s == NULL)
    {
        printf("No hay comandos pendientes para ejecutar.\n");
        return;
    }
    // Extraer nodo del frente de la cola
    comandNode *temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL)
    {
        q->rear = NULL;
    }
    printf("Ejecutando comando ID: %d, Accion: %s\n", temp->ID, temp->action);
    // Insertar el MISMO nodo directamente en el tope de la pila
    temp->next = s->top;
    s->top = temp;
    printf("Comando ejecutado y movido a la pila de deshacer.\n");
}

void undo_command(stack *s)
{
    if (is_Stack_Empty(s))
    {
        printf("No hay comandos para deshacer.\n");
        return;
    }
    comandNode *temp = s->top;
    printf("Deshaciendo comando ID: %d, Accion: %s\n", temp->ID, temp->action);
    s->top = s->top->next;
    free(temp);
    printf("Comando deshecho exitosamente.\n");
}

void free_queue(queue **q)
{
    if (q == NULL || *q == NULL)
        return;
    while ((*q)->front != NULL)
    {
        comandNode *temp = (*q)->front;
        (*q)->front = (*q)->front->next;
        free(temp);
    }
    (*q)->rear = NULL;
    free(*q);
    *q = NULL;
}

void free_stack(stack **s)
{
    if (s == NULL || *s == NULL)
        return;
    while ((*s)->top != NULL)
    {
        comandNode *temp = (*s)->top;
        (*s)->top = (*s)->top->next;
        free(temp);
    }
    free(*s);
    *s = NULL;
}
// Hasta aqui llegan los metodos de la fase 3 (pila y cola)

//  E S T A C I O N   V I G I A
int main(void)
{
    short int Option = 0;
    int ID_gen = 0;
    forward_list *temperature_register = NULL;
    forward_list *registered_alerts = NULL;

    // Inicializando la pila y la cola como punteros para la fase 3
    queue *command_queue = create_Queue();
    stack *undo_stack = create_Stack();
    if (command_queue == NULL || undo_stack == NULL)
    {
        free_queue(&command_queue);
        free_stack(&undo_stack);
        return 1;
    }
    int comand_ID_gen = 1;
    //

    print_welcoming();
    do
    { // Aqui comienza el ciclo principal

        print_menu();
        Input(SALIR, DESHACER_COMANDO, &Option, "Escoje la operacion que desea realizar: ");
        printf("\n");

        switch (Option){
        case SALIR: break;
        case CAPTURAR_LECTURA:
        {
            // Capturando la lectura
            short int sub_option = 0;
            size_t n_elements_buffer = 1;
            lecture *lecture_buffer = (lecture *)malloc(sizeof(lecture) * n_elements_buffer);
            if (lecture_buffer == NULL) {
                printf("Oops! It has ocurred an error trying to make a new lecture.\n");
                break;
            }
            // Creando el ciclo para agregar lecturas indefinidamente
            do
            {
                double new_value = 0;
                printf("Cual fue la ultima temperatura medida en Celcius? ");
                scanf(" %lf", &new_value);

                // Corrigiendo al lectura por si se introduce una erronea
                if (new_value < MINIMUM_CELSIUS_TEMPERATURE) {
                    new_value = MINIMUM_CELSIUS_TEMPERATURE;
                }
                // Generando los identificadores
                int new_time = 12;
                ID_gen++;

                lecture new_lecture = {ID_gen, new_time, new_value};
                lecture_buffer[n_elements_buffer - 1] = new_lecture;

                Input(1, 2, &sub_option, "Desea agregar otro elemento? [ 1: Si | 2: No ]: ");
                if (sub_option == 2) break; // Si no se agregan mas elementos, simplemente se rompe el ciclo

                // Sino, se agrega un elemento mas con realloc()
                lecture *aux_buffer = (lecture *)realloc(lecture_buffer, sizeof(lecture) * (n_elements_buffer + 1));
                if (aux_buffer == NULL)
                {
                    printf("Oops! It has ocurred an error trying to make a new lecture.\n");
                    break;
                }
                lecture_buffer = aux_buffer;
                n_elements_buffer++;

            } while (1);

            printf("\n"); // Acomodando la consola

            // Creando nueva lectura
            insert_forward_lectures(&temperature_register, lecture_buffer, n_elements_buffer);
            // Generando alertas si la temperatura se sale de los limites
            insert_forward_alerts(&registered_alerts, lecture_buffer, n_elements_buffer, 80, 20);

            if (lecture_buffer != NULL) free(lecture_buffer);

            break;
        }
        case VER_LECTURAS:
        {
            printf("------------- Temperaturas Registradas en Celcius -------------\n");
            read_forward_lectures(&temperature_register);
            printf("---------------------------------------------------------------\n\n");
            break;
        }
        case VER_REGISTRO:
        {
            printf("------------------ !!! Alertas Generadas !!! ------------------\n");
            read_forward_alerts(&registered_alerts);
            printf("---------------------------------------------------------------\n\n");
            break;
        }
        case ENVIAR_COMANDO:
        {
            char action_input[50];
            printf("Ingrese la accion a enviar al actuador: ");
            if (scanf(" %49[^\n]", action_input) == 1)
            {
                // Limpiar caracteres sobrantes hasta fin de linea
                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                // Llama a enqueue para agregar la orden a la cola
                enqueue(command_queue, comand_ID_gen++, action_input);
                printf("Comando guardado en la cola (ID: %d).\n\n", comand_ID_gen - 1);
            }
            else
            {
                printf("Error al capturar la accion del actuador.\n\n");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
            }
            break;
        }
        case EJECUTAR_COMANDOS:
        {
            if (is_Queue_Empty(command_queue))
            {
                printf("No hay comandos pendientes para ejecutar.\n\n");
            }
            else
            {
                printf("--- Ejecutando Comandos Pendientes ---\n");
                while (!is_Queue_Empty(command_queue))
                {
                    execute_command(command_queue, undo_stack);
                }
                printf("--------------------------------------\n\n");
            }
            break;
        }
        case DESHACER_COMANDO:
        {
            undo_command(undo_stack);
            printf("\n");
            break;
        }
        default:
            printf("Opcion no valida. Intente de nuevo.\n\n");
            break;
        }

    } while (Option != 0); // Aqui termina el ciclo principal

    // Liberando la memoria
    free_whole_forward(&temperature_register);
    free_whole_forward(&registered_alerts);
    // Implementacion de liberacion de memoria para la
    // fase 3 (pila y cola con punteros)
    free_queue(&command_queue);
    free_stack(&undo_stack);

    return 0;
}
