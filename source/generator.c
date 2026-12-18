#include "generator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static const char *TITLES[] = {"О сходимости обобщённых спектральных рядов в банаховых пространствах", 
    "Влияние топологических дефектов на квантовый фазовый переход в двумерных сверхрешётках", 
    "Синтез и каталитическая активность биметаллических наночастиц на углеродных носителях", 
    "Роль микроРНК в регуляции апоптоза нейронов при гипоксии", 
    "Маркеры эндотелиальной дисфункции как предикторы кардиоваскулярных исходов у пациентов старше 65 лет",
    "Гибридные архитектуры трансформеров для задач автоматической верификации программ",
    "Палеомагнитная реконструкция тектонических событий в восточной части Сибирской платформы",
    "Динамика видового разнообразия почвенных беспозвоночных в зоне техногенного загрязнения",
    "Моделирование аккреционных дисков компактных двойных систем по данным фотометрического мониторинга",
    "Торговые пути и урбанизация: освоение степных территорий юга России в XVII–XIX веках",
    "Когнитивные механизмы метафоризации в профессиональном дискурсе инженеров",
    "Эффект цифровой детоксикации на регуляцию внимания у студентов: рандомизированное пилотное исследование",
    "Цифровые платформы и трансформация региональных рынков труда: панельный анализ данных",
    "Межпоколенческая динамика жизненных стратегий городской молодёжи в условиях неопределённости",
    "Перовскитные композиции для термоэлектрических преобразователей: влияние допирования на эффективность",
    "Агроэкологическая оценка севооборотов с промежуточными культурами в условиях нечернозёмной зоны"};

static const char *AUTHORS[] = {"Петров", "Смирнов", "Васильев", "Михайлов", "Фёдоров", "Соколов", "Новиков", "Павлов",
        "Семёнов", "Голубев", "Щукин", "Харитонов", "Ершов", "Устинов", "Трофимов", "Щуров"};

static const char *INITIALS[] = {"А.М.", "В.А", "Ф.М.", "В.Г.", "А.С.", "Н.П.", "Н.В.", "В.И.", "И.В.", "И.А.", "К.П.", "П.П.", "М.Ю.",
        "П.И.", "М.И.", "Н.А."};

static const char *JOURNALS[] = {"Агрохимия", "Акустический журнал", "Астрономический вестник", "Биологоя моря", "Биоорганическая химия",
        "Вестник РАН", "Вопросы ихтиологии", "Вулканология и сейсмология", "Журнал высшей нервной деятельности им. И.П. Павлова", "Известия Русского географического общества",
        "Лесоведение", "Нефтехимия", "Паразитология", "Современная Европа", "Этнографическое обозрение", "Палеонтологический журнал"};

static int rand_int(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

void generate_bank(Container *c, size_t n) {
    srand((unsigned)time(NULL));
    for (size_t i = 0; i < n; i++) {
        Publication p = publication_create(
            TITLES[rand() % (sizeof(TITLES)/sizeof(TITLES[0]))],
            AUTHORS[rand() % (sizeof(AUTHORS)/sizeof(AUTHORS[0]))],
            INITIALS[rand() % (sizeof(INITIALS)/sizeof(INITIALS[0]))],
            JOURNALS[rand() % (sizeof(JOURNALS)/sizeof(JOURNALS[0]))],
            rand_int(1990, 2024), rand_int(1, 100),
            rand() % 2, rand_int(1, 500), rand_int(0, 10000));
        container_push_back(c, p);
    }
}

bool generate_via_llm(Container *c, size_t n) {
    const char *url = getenv("LLM_API_URL");
    const char *key = getenv("LLM_API_KEY");
    const char *model = getenv("LLM_MODEL");
    if (!url || !key || !model) return false;

    char prompt[1024];
    snprintf(prompt, sizeof(prompt),
        "Сгенерируй %zu научных публикаций в формате CSV, по одной в строке, "
        "поля: title,author,initials,journal,year,volume,rinc,pages,citations. "
        "Без заголовка. rinc = 1/0. Значения через запятую, без кавычек.",
        n);

    char esc[2048]; size_t ei = 0;
    for (const char *p = prompt; *p && ei + 2 < sizeof(esc); p++) {
        if (*p == '"' || *p == '\\') esc[ei++] = '\\';
        esc[ei++] = *p;
    }
    esc[ei] = '\0';

    char body[4096];
    snprintf(body, sizeof(body),
        "{\"model\":\"%s\",\"messages\":[{\"role\":\"user\",\"content\":\"%s\"}]}",
        model, esc);

    char tmp_req[] = "/tmp/llm_req_XXXXXX";
    char tmp_res[] = "/tmp/llm_res_XXXXXX";
    int fd1 = mkstemp(tmp_req);
    int fd2 = mkstemp(tmp_res);
    if (fd1 < 0 || fd2 < 0) { return false; }
    FILE *fr = fdopen(fd1, "w");
    fputs(body, fr); fclose(fr);

    char cmd[2048];
    snprintf(cmd, sizeof(cmd),
        "curl -s -X POST '%s' -H 'Content-Type: application/json' "
        "-H 'Authorization: Bearer %s' --data-binary @%s -o %s",
        url, key, tmp_req, tmp_res);
    int rc = system(cmd);
    (void)rc;

    FILE *fresp = fopen(tmp_res, "r");
    if (!fresp) { return false; }
    char resp[65536];
    size_t rlen = fread(resp, 1, sizeof(resp) - 1, fresp);
    resp[rlen] = '\0';
    fclose(fresp);
    remove(tmp_req); remove(tmp_res);

    char *content = strstr(resp, "\"content\":\"");
    bool ok = false;
    if (content) {
        content += 11;
        char *end = content;
        while (*end) {
            if (*end == '\\' && end[1] == 'n') { *end = '\n'; end++; continue; }
            if (*end == '"') break;
            end++;
        }
        *end = '\0';

        size_t added = 0;
        char *saveptr = NULL;
        char *line = strtok_r(content, "\n", &saveptr);
        while (line && added < n) {
            while (*line && (*line == ' ' || (*line >= '0' && *line <= '9')
                   || *line == '.' || *line == '-')) line++;
            if (!*line) { line = strtok_r(NULL, "\n", &saveptr); continue; }

            Publication p;
            char f[9][256] = {{0}};
            const char *cur = line;
            char buf[256];
            for (int i = 0; i < 9; i++) {
                extern char* read_csv_field(const char **, char*, size_t);
                read_csv_field(&cur, buf, sizeof(buf));
                strncpy(f[i], buf, 255);
            }
            p = publication_create(f[0], f[1], f[2], f[3],
                                   atoi(f[4]), atoi(f[5]), atoi(f[6]) != 0,
                                   atoi(f[7]), atoi(f[8]));
            container_push_back(c, p);
            added++;
            line = strtok_r(NULL, "\n", &saveptr);
        }
        ok = (added > 0);
    }

    if (!ok) {
        generate_bank(c, n);
    }
    return ok;
}