/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoLab1Sink
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов CEcoLab1Sink
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoLab1Sink.h"
#include "IEcoConnectionPointContainer.h"
#include <stdio.h>
#include "IEcoLab1Events.h"
#include <windows.h>
#include <time.h>
#include <math.h>

/* Цвета */
#ifndef FOREGROUND_CYAN
#define FOREGROUND_CYAN (FOREGROUND_BLUE | FOREGROUND_GREEN)
#endif
#ifndef FOREGROUND_YELLOW
#define FOREGROUND_YELLOW (FOREGROUND_RED | FOREGROUND_GREEN)
#endif
#ifndef BACKGROUND_YELLOW
#define BACKGROUND_YELLOW (BACKGROUND_RED | BACKGROUND_GREEN)
#endif

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_QueryInterface(/* in */ struct IEcoLab1Events* me, /* in */ const UGUID* riid, /* out */ void** ppv) {
    if ( IsEqualUGUID(riid, &IID_IEcoLab1Events ) ) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown ) ) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return 0;
    }

    *ppv = 0;

    return -1;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoLab1Sink_AddRef(/* in */ struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return -1;
    }

    pCMe->m_cRef++;
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoLab1Sink_Release(/* in */ struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    --pCMe->m_cRef;

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoLab1Sink((IEcoLab1Events*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция OnMyCallback
 * </сводка>
 *
 * <описание>
 *   Функция обратного вызова
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_OnMyCallback(/* in */ struct IEcoLab1Events* me, /* in */ char_t* Name) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return -1;
    }


    return 0;
}

/* Функция для очистки экрана */
void clear_screen() {
    COORD topLeft = {0, 0};
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen;
    DWORD written;

    GetConsoleScreenBufferInfo(console, &screen);
    FillConsoleOutputCharacterA(console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    FillConsoleOutputAttribute(console, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE, screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    SetConsoleCursorPosition(console, topLeft);
}

/* Функция для установки позиции курсора */
void set_cursor_position(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


/* Функция для визуализации массива */
void visualize_array(CEcoLab1Sink* pCMe, int16_t highlight1, int16_t highlight2) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int32_t i;
    int32_t min;
    int32_t max;
    WORD color;
    int max_height;
    int height;
    int j;
    
    if (pCMe == 0 || pCMe->m_pArray == 0 || pCMe->m_arraySize == 0) return;
    
    min = pCMe->m_pArray[0];
    max = pCMe->m_pArray[0];
    
    for (i = 0; i < pCMe->m_arraySize; i++) {
        if (pCMe->m_pArray[i] < min) min = pCMe->m_pArray[i];
        if (pCMe->m_pArray[i] > max) max = pCMe->m_pArray[i];
    }
    
    set_cursor_position(0, 6);
    
    SetConsoleTextAttribute(hConsole, FOREGROUND_CYAN | FOREGROUND_INTENSITY);
    printf("Array Visualization:\n");
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
    
    printf("Values: ");
    for (i = 0; i < pCMe->m_arraySize; i++) {
        color = FOREGROUND_GREEN | FOREGROUND_INTENSITY;

        if (i == highlight1 || i == highlight2) {
            SetConsoleTextAttribute(hConsole, BACKGROUND_YELLOW | FOREGROUND_RED | FOREGROUND_INTENSITY);
            printf(" [%d] ", pCMe->m_pArray[i]);
        } else {
            SetConsoleTextAttribute(hConsole, color);
            printf(" %d ", pCMe->m_pArray[i]);
        }
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
    }
    printf("\n");

}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortSwap(/* in */ struct IEcoLab1Events* me, /* in */ int16_t indexSrc, /* in */ int16_t indexDst) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    double elapsed;

    if (me == 0 ) {
        return -1;
    }

    pCMe->m_iStep++;
    pCMe->m_swapCount++;
    
    elapsed = ((double)(clock() - pCMe->m_startTime)) / CLOCKS_PER_SEC;

    set_cursor_position(0, 3);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("Live Stats: ");
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
    printf("Step: %-6d | Swaps: %-6d | Time: %.3f sec | Speed: %.1f swaps/sec", 
           pCMe->m_iStep, 
           pCMe->m_swapCount,
           elapsed,
           elapsed > 0 ? pCMe->m_swapCount / elapsed : 0);
    
    visualize_array(pCMe, indexSrc, indexDst);
    
    if (indexSrc >= 0 && indexDst >= 0 && indexSrc < pCMe->m_arraySize && indexDst < pCMe->m_arraySize) {
        set_cursor_position(0, 6 + 3);
        SetConsoleTextAttribute(hConsole, FOREGROUND_YELLOW | FOREGROUND_INTENSITY);
        printf("Swapping: [%d] <-> [%d]  (%d <-> %d)", 
               indexSrc, indexDst, 
               pCMe->m_pArray[indexSrc], pCMe->m_pArray[indexDst]);
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
    }
    
    Sleep(100);
    
    fflush(stdout);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortStart(/* in */ struct IEcoLab1Events* me, /* in */ int32_t* array, /* in */ int32_t arraySize) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int i;

    if (me == 0 ) {
        return -1;
    }

    pCMe->m_iStep = 0;
    pCMe->m_swapCount = 0;
    pCMe->m_arraySize = arraySize;
    pCMe->m_pArray = array; 
    pCMe->m_startTime = clock();
    
    clear_screen();
    
    SetConsoleTextAttribute(hConsole, FOREGROUND_CYAN | FOREGROUND_INTENSITY);
    printf("===============================================================\n");
    printf("          SMOOTHSORT VISUALIZATION                            \n");
    printf("===============================================================\n");
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
    
    printf("\nArray Size: %d elements\n", arraySize);
    printf("Algorithm: SmoothSort (Leonardo Heap Sort)\n");
    printf("---------------------------------------------------------------\n\n");
    
    visualize_array(pCMe, -1, -1);
    
    fflush(stdout);
    return 0;
}

int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortComplete(/* in */ struct IEcoLab1Events* me, /* in */ int32_t* sortedArray, /* in */ int32_t arraySize) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    double elapsed;
    int i;
    int32_t min;
    int32_t max;
    int final_y;
    WORD color;

    if (me == 0 ) {
        return -1;
    }

    elapsed = ((double)(clock() - pCMe->m_startTime)) / CLOCKS_PER_SEC;
    
    pCMe->m_pArray = sortedArray;
    
    min = sortedArray[0];
    max = sortedArray[0];
    
    for (i = 0; i < arraySize; i++) {
        if (sortedArray[i] < min) min = sortedArray[i];
        if (sortedArray[i] > max) max = sortedArray[i];
    }
    

    visualize_array(pCMe, -1, -1);
    
    printf("\n");
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("Sorted Sequence: ");
    SetConsoleTextAttribute(hConsole, FOREGROUND_CYAN | FOREGROUND_INTENSITY);
    for (i = 0; i < arraySize; i++) {
        color = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        SetConsoleTextAttribute(hConsole, color);
        printf("%d", sortedArray[i]);
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
        if (i < arraySize - 1) {
            SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            printf(" -> ");
            SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE);
        }
    }
    
    fflush(stdout);
    return 0;
}


/*
 *
 * <сводка>
 *   Функция Advise
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_Advise(/* in */ struct CEcoLab1Sink* me, /* in */IEcoLab1 *pIEcoLab1) {
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    int16_t result = 0;
    IEcoLab1Events* pIEvents = (IEcoLab1Events*)me;

    if (me == 0 || pIEcoLab1 == 0) {
        return -1;
    }

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoConnectionPointContainer, (void**)&pCPC);
    if (result != 0 || pCPC == 0) {
        return -1; /* Не удалось получить интерфейс контейнера точек подключения */
    }

    result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
    pCPC->pVTbl->Release(pCPC);
    pCPC = 0;
    
    if (result != 0 || pCP == 0) {
        return -1; /* Не удалось найти точку подключения */
    }

    result = pCP->pVTbl->Advise(pCP, (IEcoUnknown*)pIEvents, &me->m_cCookie);
    pCP->pVTbl->Release(pCP);
    pCP = 0;

    return result;
}

/*
 *
 * <сводка>
 *   Функция Unadvise
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoLab1Sink_Unadvise(/* in */ struct CEcoLab1Sink* me, /* in */IEcoLab1 *pIEcoLab1) {
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint * pCP = 0;
    int16_t result = 0;

    if (me->m_cCookie) {
        result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoConnectionPointContainer, (void**)&pCPC);
        if (result == 0) {
            result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
            pCPC->pVTbl->Release(pCPC);
            pCPC = 0;
            if (result == 0) {
                result = pCP->pVTbl->Unadvise(pCP, me->m_cCookie);
                pCP->pVTbl->Release(pCP);
                pCP = 0;
            }
        }
    }
    return result;
}

/* Create Virtual Table IEcoLab1VTblEvents */
IEcoLab1VTblEvents g_x2D2E3B9214F248A6A09ECB494B59C795VTblEvents = {
    CEcoLab1Sink_QueryInterface,
    CEcoLab1Sink_AddRef,
    CEcoLab1Sink_Release,
    CEcoLab1Sink_OnMyCallback,
    CEcoLab1Sink_OnSortSwap,
    CEcoLab1Sink_OnSortStart,
    CEcoLab1Sink_OnSortComplete
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция создания экземпляра
 * </описание>
 *
 */
int16_t ECOCALLMETHOD createCEcoLab1Sink(/* in */ IEcoMemoryAllocator1* pIMem, /* out */ IEcoLab1Events** ppIEcoLab1Events) {
    int16_t result = -1;
    CEcoLab1Sink* pCMe = 0;

    /* Проверка указателей */
    if (ppIEcoLab1Events == 0 || pIMem == 0 ) {
        return result;
    }

    /* Выделение памяти для данных экземпляра */
    pCMe = (CEcoLab1Sink*)pIMem->pVTbl->Alloc(pIMem, sizeof(CEcoLab1Sink));

    /* Сохранение указателя на интерфейс для работы с памятью */
    pCMe->m_pIMem = pIMem;
    pCMe->m_pIMem->pVTbl->AddRef(pCMe->m_pIMem);

    /* Установка счетчика ссылок на компонент */
    pCMe->m_cRef = 1;

    /* Инициализация счетчика шагов */
    pCMe->m_iStep = 0;

    /* Инициализация cookie */
    pCMe->m_cCookie = 0;

    /* Инициализация данных визуализации */
    pCMe->m_pArray = 0;
    pCMe->m_arraySize = 0;
    pCMe->m_swapCount = 0;
    pCMe->m_startTime = 0;

    /* Инициализация вспомогательных функций */
    pCMe->Advise = CEcoLab1Sink_Advise;
    pCMe->Unadvise = CEcoLab1Sink_Unadvise;

    /* Создание таблицы функций интерфейса IEcoP2PEvents */
    pCMe->m_pVTblIEcoLab1Events = &g_x2D2E3B9214F248A6A09ECB494B59C795VTblEvents;

    *ppIEcoLab1Events = (IEcoLab1Events*)pCMe;

    return 0;
};

/*
 *
 * <сводка>
 *   Функция Delete
 * </сводка>
 *
 * <описание>
 *   Функция освобождения экземпляра
 * </описание>
 *
 */
void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)pIEcoLab1Events;
    IEcoMemoryAllocator1* pIMem = 0;

    if (pIEcoLab1Events != 0 ) {
        pIMem = pCMe->m_pIMem;
        /* Освобождение */
        pIMem->pVTbl->Free(pIMem, pCMe);
        pIMem->pVTbl->Release(pIMem);
    }
};
