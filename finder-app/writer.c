
#include<stdio.h>
#include<stdlib.h>
#include<syslog.h>
#include<errno.h>
#include<string.h>


int main(int argc, char *argv[])
{

	if (argc != 3)
	{
		fprintf(stderr,"Usage: %s <writefile> <writestr>\n", argv[0]);
		return EXIT_FAILURE;
	}

	char *writefile = argv[1];
	char *writestr = argv[2];

	openlog(argv[0], 0, LOG_USER);


	FILE *fp = fopen(writefile, "w");
	if(fp == NULL)
	{
		perror("fopen");

		syslog(LOG_ERR,"Failed to  open the file %s: %s", writefile, strerror(errno));
		closelog();

		return EXIT_FAILURE;
	}

	syslog(LOG_DEBUG,"Writing %s to %s", writestr, writefile);

	if(fprintf(fp, "%s", writestr) < 0)
	{
		perror("fprintf");

		syslog(LOG_ERR,"Failed to write to %s: %s", writefile,strerror(errno));

		fclose(fp);
		closelog();

		return EXIT_FAILURE;
	}

 	if (fclose(fp) == EOF)
	{
        	perror("fclose");

        	syslog(LOG_ERR,
               		"Failed to close %s : %s", writefile, strerror(errno));

        	closelog();
        	return EXIT_FAILURE;
    	}

	closelog();

	return EXIT_SUCCESS;

}
