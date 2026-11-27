# INSTALL

Build the extension with mSDK for the server release you intend to use.
Stage the resulting shared library in the server's plugin directory and
run the registration statement with an authorized account.

## MariaDB

Stage `fosdem.so`, then run:

```sql
INSTALL SONAME 'fosdem';
```

## MySQL

Stage `component_fosdem.so`, then run:

```sql
INSTALL COMPONENT 'file://component_fosdem';
```

## Marina

On a server with Marina installed, use the name shown in the catalog.
The following example permits community builds. Update the name and
trust label to match your listing.

```sql
SELECT marina_install('fosdem@community');
```

# USAGE

```sql
SELECT HELLO_FOSDEM();
```

<!-- TODO: Add representative SQL, expected results, and any prerequisites. -->

See the project README for build and test instructions.
