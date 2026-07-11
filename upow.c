/*
 * U-POWER Article Calculator
 * Author: Nnamdi Michael Okpala / OBINexus Computing
 *
 * Standard: C11
 *
 * Build:
 *   gcc -std=c11 -Wall -Wextra -Wpedantic upow.c -o upow
 *
 * Run:
 *   ./upow 60
 */

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define UPOWER_MIN_ARTICLE 1
#define UPOWER_MAX_ARTICLE 625

#define DOMAIN_COUNT 5
#define DIMENSION_COUNT 5
#define SUBRIGHT_COUNT 5
#define IMPLEMENTATION_COUNT 5

typedef struct {
    const char *code;
    const char *name;
    const char *description;
} UpowComponent;

typedef struct {
    const char *code;
    const char *name;
    const char *sense;
    const char *sensory_right;
    const char *description;
} UpowDomain;

typedef struct {
    int article;
    int domain_index;
    int dimension_index;
    int subright_index;
    int implementation_index;
} UpowAddress;

static const UpowDomain DOMAINS[DOMAIN_COUNT] = {
    {
        "D1",
        "Existence",
        "Sight / Physical Presence",
        "Right to be seen, recognised and occupy physical space",
        "Right to exist, be seen, occupy space, housing and shelter"
    },
    {
        "D2",
        "Communication",
        "Hearing / Expression",
        "Right to speak, be heard and access information",
        "Right to language, communication and access to information"
    },
    {
        "D3",
        "Autonomy",
        "Touch / Agency",
        "Right to control contact, consent and personal action",
        "Right to self-determination, consent and bodily integrity"
    },
    {
        "D4",
        "Sustenance",
        "Taste / Nutrition",
        "Right to nourishment, water and material support",
        "Right to food, water, welfare and economic participation"
    },
    {
        "D5",
        "Environment",
        "Smell / Sensing",
        "Right to sense and respond to environmental conditions",
        "Right to safety, community and environmental awareness"
    }
};

static const UpowComponent DIMENSIONS[DIMENSION_COUNT] = {
    {
        "CR",
        "Civil Rights",
        "Human Rights Act 1998 and ECHR rights"
    },
    {
        "ER",
        "Equality Rights",
        "Equality Act 2010"
    },
    {
        "SR",
        "Social Rights",
        "Care Act 2014 and Children Act 1989"
    },
    {
        "ECR",
        "Economic Rights",
        "Welfare, employment and economic legislation"
    },
    {
        "ENV",
        "Environmental Rights",
        "Environmental, housing and health-and-safety legislation"
    }
};

static const UpowComponent SUBRIGHTS[SUBRIGHT_COUNT] = {
    {
        "AC",
        "Access",
        "Positive entitlement to receive"
    },
    {
        "EN",
        "Enforcement",
        "Mechanism compelling compliance"
    },
    {
        "RM",
        "Remedy",
        "Process used to correct violations"
    },
    {
        "ND",
        "Non-Discrimination",
        "Protection against discriminatory treatment"
    },
    {
        "PA",
        "Participation",
        "Right to engage in decisions"
    }
};

static const char *IMPLEMENTATIONS[IMPLEMENTATION_COUNT] = {
    "Primary Duty",
    "Procedural Safeguard",
    "Enforcement Mechanism",
    "Redress Pathway",
    "Monitoring and Review"
};

/*
 * Converts a 1-based U-POWER article number into its component indices.
 *
 * Article layout:
 *
 *   5 domains
 *   × 5 dimensions
 *   × 5 sub-rights
 *   × 5 implementation layers
 *   = 625 articles
 */
static int upow_decode(int article, UpowAddress *result)
{
    int index;
    int remainder;

    if (result == NULL) {
        return 0;
    }

    if (article < UPOWER_MIN_ARTICLE ||
        article > UPOWER_MAX_ARTICLE) {
        return 0;
    }

    /*
     * Convert the public 1-based article number into a 0-based index.
     */
    index = article - 1;

    result->article = article;

    /*
     * Each domain contains:
     * 5 dimensions × 5 sub-rights × 5 layers = 125 articles.
     */
    result->domain_index = index / 125;
    remainder = index % 125;

    /*
     * Each dimension contains:
     * 5 sub-rights × 5 layers = 25 articles.
     */
    result->dimension_index = remainder / 25;
    remainder %= 25;

    /*
     * Each sub-right contains five implementation layers.
     */
    result->subright_index = remainder / 5;
    result->implementation_index = remainder % 5;

    return 1;
}

/*
 * Performs the inverse calculation:
 * converts four zero-based component indices into an article number.
 */
static int upow_encode(
    int domain_index,
    int dimension_index,
    int subright_index,
    int implementation_index
)
{
    if (domain_index < 0 || domain_index >= DOMAIN_COUNT ||
        dimension_index < 0 || dimension_index >= DIMENSION_COUNT ||
        subright_index < 0 || subright_index >= SUBRIGHT_COUNT ||
        implementation_index < 0 ||
        implementation_index >= IMPLEMENTATION_COUNT) {
        return -1;
    }

    return domain_index * 125
         + dimension_index * 25
         + subright_index * 5
         + implementation_index
         + 1;
}

static void upow_print(const UpowAddress *address)
{
    const UpowDomain *domain;
    const UpowComponent *dimension;
    const UpowComponent *subright;
    const char *implementation;
    int verification;

    if (address == NULL) {
        return;
    }

    domain = &DOMAINS[address->domain_index];
    dimension = &DIMENSIONS[address->dimension_index];
    subright = &SUBRIGHTS[address->subright_index];
    implementation =
        IMPLEMENTATIONS[address->implementation_index];

    verification = upow_encode(
        address->domain_index,
        address->dimension_index,
        address->subright_index,
        address->implementation_index
    );

    printf("U-POWER ARTICLE %d\n", address->article);
    printf("===================\n\n");

    printf(
        "Address: %s.%s.%s.%d\n\n",
        domain->code,
        dimension->code,
        subright->code,
        address->implementation_index + 1
    );

    printf("Sensory domain\n");
    printf("  Code:          %s\n", domain->code);
    printf("  Domain:        %s\n", domain->name);
    printf("  Sense:         %s\n", domain->sense);
    printf("  Sensory right: %s\n", domain->sensory_right);
    printf("  Meaning:       %s\n\n", domain->description);

    printf("Rights dimension\n");
    printf("  Code:        %s\n", dimension->code);
    printf("  Name:        %s\n", dimension->name);
    printf("  Legislation: %s\n\n", dimension->description);

    printf("Sub-right\n");
    printf("  Code:        %s\n", subright->code);
    printf("  Name:        %s\n", subright->name);
    printf("  Meaning:     %s\n\n", subright->description);

    printf("Implementation\n");
    printf(
        "  Layer:       %d\n",
        address->implementation_index + 1
    );
    printf("  Name:        %s\n\n", implementation);

    printf("Verification: article %d\n", verification);
}

static int parse_article(const char *text, int *article)
{
    char *end = NULL;
    long value;

    if (text == NULL || article == NULL) {
        return 0;
    }

    errno = 0;
    value = strtol(text, &end, 10);

    if (errno == ERANGE ||
        end == text ||
        *end != '\0' ||
        value < INT_MIN ||
        value > INT_MAX) {
        return 0;
    }

    *article = (int)value;
    return 1;
}

static void print_usage(const char *program_name)
{
    fprintf(
        stderr,
        "Usage: %s <article-number>\n"
        "\n"
        "Article number must be between %d and %d.\n"
        "\n"
        "Example:\n"
        "  %s 60\n",
        program_name,
        UPOWER_MIN_ARTICLE,
        UPOWER_MAX_ARTICLE,
        program_name
    );
}

int main(int argc, char **argv)
{
    int article;
    UpowAddress address;

    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (!parse_article(argv[1], &article)) {
        fprintf(stderr, "Error: invalid article number '%s'.\n", argv[1]);
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (!upow_decode(article, &address)) {
        fprintf(
            stderr,
            "Error: article must be between %d and %d.\n",
            UPOWER_MIN_ARTICLE,
            UPOWER_MAX_ARTICLE
        );
        return EXIT_FAILURE;
    }

    upow_print(&address);
    return EXIT_SUCCESS;
}