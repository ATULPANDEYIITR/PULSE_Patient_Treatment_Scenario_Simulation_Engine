# Security policy

## Scope

PULSE is a local, educational software demonstration. It uses fictional inputs and arbitrary simulation units. It is not a medical device, clinical decision-support system, diagnostic tool, or treatment recommendation system.

Do not enter, import, or commit personal data, protected health information, patient records, credentials, or other confidential information. The current application has no network client, database, telemetry, authentication, or remote storage.

## Scenario file handling

Scenario CSV files are read locally by the command-line process. The program does not upload, transmit, or persist scenario files. The reader enforces a 64 KiB total file-size limit, a 1 KiB line limit, one to twelve options, strict field counts, finite numeric values, and identifier validation.

Do not place names, dates of birth, medical-record numbers, protected health information, actual patient histories, or confidential clinical data in scenario files. The example file contains fictional values only.

## Reporting a vulnerability

Do not include sensitive information in a public issue. Use GitHub's private vulnerability reporting for this repository when it is enabled. Otherwise, contact the repository owner through a private GitHub channel and provide a concise reproduction, impact, and affected commit. Do not publish exploit details before a fix is available.

## Supported versions

Only the latest default-branch state is supported.
