char *secure_getenv(const char *name);

/* A null name has no characters. Returning here is the wrong outcome. */
int main(void)
{
    (void)secure_getenv(0);
    return 0;
}
