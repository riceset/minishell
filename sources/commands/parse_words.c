#include "minishell.h"
#include <ctype.h>

static int shell_operator(char c)
{
    return (c == '|' || c == '<' || c == '>' || c == ';' || c == '&');
}

static char *parse_word(const char **line)
{
    char *word = malloc(ft_strlen(*line) + 1);
    char quote = 0;
    size_t i = 0;

    if (!word)
        return (NULL);
    while (**line && (quote || !isspace((unsigned char)**line)))
    {
        char c = *(*line)++;
        if (!quote && shell_operator(c))
            return (free(word), NULL);
        if (c == '\\' && quote != '\'')
        {
            if (!**line)
                return (free(word), NULL);
            word[i++] = *(*line)++;
        }
        else if (quote && c == quote)
            quote = 0;
        else if (!quote && (c == '\'' || c == '"'))
            quote = c;
        else
            word[i++] = c;
    }
    if (quote)
        return (free(word), NULL);
    word[i] = '\0';
    return (word);
}

char **parse_words(const char *line)
{
    char **words = ft_calloc(ft_strlen(line) + 1, sizeof(char *));
    size_t count = 0;

    if (!words)
        return (NULL);
    while (*line)
    {
        while (isspace((unsigned char)*line))
            line++;
        if (!*line)
            break ;
        words[count] = parse_word(&line);
        if (!words[count++])
        {
            fprintf(stderr, "minishell: invalid quote, escape, or unsupported operator\n");
            ft_matrixfree(words);
            return (NULL);
        }
    }
    return (words);
}
