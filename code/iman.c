#include "common.h"

#define BUFFER_SIZE 10000

// Function to strip HTML tags from a string
void strip_html_tags(char *str) {
    char *p = str;
    int in_tag = 0;

    while (*str) {
        if (*str == '<') {
            in_tag = 1;
        } else if (*str == '>') {
            in_tag = 0;
            str++;
            continue;
        }

        if (!in_tag) {
            *p++ = *str;
        }
        str++;
    }
    *p = '\0';
}

// Function to replace HTML entities with their corresponding characters
void replace_html_entities(char *str) {
    char *p = str;

    while (*str) {
        if (strncmp(str, "&lt;", 4) == 0) {
            *p++ = '<';
            str += 4;
        } else if (strncmp(str, "&gt;", 4) == 0) {
            *p++ = '>';
            str += 4;
        } else if (strncmp(str, "&amp;", 5) == 0) {
            *p++ = '&';
            str += 5;
        } else {
            *p++ = *str++;
        }
    }
    *p = '\0';
}

void fetch_man_page(const char *command_name) {
    const char *host = "man.he.net";
    const char *path_format = "/?topic=%s&section=all";
    char path[256];
    snprintf(path, sizeof(path), path_format, command_name);

    struct hostent *server = gethostbyname(host);
    if (server == NULL) {
        printf("No such host: %s\n", host);
        return;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        return;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80); // HTTP port
    memcpy(&serv_addr.sin_addr.s_addr, server->h_addr_list[0], server->h_length);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        close(sockfd);
        exit(1);
    }

    char request[512];
    snprintf(request, sizeof(request),
             "GET %s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n"
             "\r\n",
             path, host);

    if (write(sockfd, request, strlen(request)) < 0) {
        perror("Error writing to socket");
        close(sockfd);
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int n;
    int header_end = 0;

    // String to hold the entire response
    char *response = NULL;
    size_t response_size = 0;

    // Read the response
    while ((n = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[n] = '\0';

        // Reallocate memory for the response
        response_size += n;
        if((response = (char *)realloc(response, response_size + 1)) == NULL) {
            perror("Error reallocating memory");
            close(sockfd);
            exit(1);
        }

        if (response == NULL) {
            perror("Error reallocating memory");
            close(sockfd);
            exit(1);
        }

        // Concatenate the buffer to the response
        strcat(response, buffer);

        // Look for the end of the headers (double newline)
        if (!header_end) {
            char *header_end_ptr = strstr(response, "\r\n\r\n");
            if (header_end_ptr) {
                header_end = 1;
                // Move pointer to the start of the body
                memmove(response, header_end_ptr + 4, response_size - (header_end_ptr - response) - 4);
                response_size -= (header_end_ptr - response) + 4;
                response[response_size] = '\0';
            }
        }
    }

    if (n < 0) {
        perror("Error reading from socket");
    }

    close(sockfd);

    // Check if the response contains a body
    if (response) {
        // Extract the <PRE> content
        char *pre_start = strstr(response, "<PRE>");
        char *pre_end = strstr(response, "</PRE>");

        if (pre_start && pre_end) {
            pre_start += 5; // Move past the "<PRE>" tag
            *pre_end = '\0'; // Null-terminate the content at the end of "</PRE>"

            // Now we have the content within the <PRE> tags
            strip_html_tags(pre_start);  // Strip HTML tags
            replace_html_entities(pre_start);  // Replace HTML entities

            // Print the formatted content
            printf("%s\n", pre_start);
        } else {
            printf("No <PRE> tag found in the response.\n");
        }
    }

    free(response);
}