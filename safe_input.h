/* safe_input.h
 *
 * Litet hjälpbibliotek för säker inläsning från strömmar (t.ex. stdin).
 * - Läser rader säkert (fgets) och tar bort radslut.
 * - Rensar bort överskjutande tecken i inmatningsströmmen om raden var för lång.
 * - Trimmar whitespace i början/slutet.
 * - Parsar heltal (long) och flyttal (double) med noggrann felkontroll.
 * - Enkla ja/nej-tolkningar (”ja/j/yes/y” och ”nej/n/no”).
 *
 * Återvänder normalt bool (true/false). Vid fel kan errno sättas:
 *  - ENOBUFS: Raden kapades p.g.a. för liten buffert (resten har slängts).
 *  - EINVAL:  Ogiltigt argument/format.
 *  - ERANGE:  Värde utanför tillåtet intervall.
 */

 #ifndef SAFE_INPUT_H
 #define SAFE_INPUT_H
 
 #include <stdio.h>
 #include <stdbool.h>
 #include <stddef.h>
 
 #ifdef __cplusplus
 extern "C" {
 #endif
 
 /* Läser en rad från 'stream' in i 'buf' (storlek 'size', inkl. '\0').
  * Tar bort avslutande '\n' om den fanns.
  * Om raden inte fick plats rensas resten av raden från strömmen och errno sätts till ENOBUFS.
  * Returnerar true vid lyckad läsning, false vid EOF/fel/trunkering.
  */
 bool si_read_line(char *buf, size_t size, FILE *stream);
 
 /* Som si_read_line(...) men från stdin. */
 bool si_read_line_stdin(char *buf, size_t size);
 
 /* Tar bort avslutande '\n' om den finns. */
 void si_chomp(char *s);
 
 /* Trimmar ledande och avslutande whitespace in-place. */
 void si_trim(char *s);
 
 /* Slänger resten av aktuell rad i strömmen till och med '\n' eller EOF. */
 void si_discard_line(FILE *stream);
 
 /* Parsar ett heltal (long) ur strängen 's'.
  * Tillåter ledande/trailing whitespace.
  * Kräver fullständig konsumtion (inga kvarvarande tecken).
  * 'base' kan vara 0 (auto som strtol), 10, 16, etc.
  * Värdet måste ligga i intervallet [min_val, max_val].
  * Returnerar true om allt OK, annars false och errno sätts till EINVAL/ERANGE.
  */
 bool si_parse_long_base(const char *s, long *out, long min_val, long max_val, int base);
 
 /* Bekvämlighetsvariant för decimala tal. */
 bool si_parse_long(const char *s, long *out, long min_val, long max_val);
 
 /* Parsar ett flyttal (double) ur 's' med fullständig konsumtion.
  * Tillåter ledande/trailing whitespace.
  * Värdet måste ligga i intervallet [min_val, max_val].
  * Returnerar true om OK, annars false och errno sätts.
  */
 bool si_parse_double(const char *s, double *out, double min_val, double max_val);
 
 /* Tolkar “ja/nej”.
  * Accepterar (case-insensitive):
  *   Ja:  "j", "ja", "y", "yes"
  *   Nej: "n", "nej", "no"
  * Returnerar 1 för ja, 0 för nej, -1 om oklart/ogiltigt.
  */
 int si_parse_yesno(const char *s);
 
 /* Kombinerade läs-och-parsa-funktioner från given ström.
  * Returnerar true om en rad kunde läsas och parsas inom intervallet, annars false.
  * Vid fel sätts errno till ENOBUFS/EINVAL/ERANGE beroende på orsak.
  */
 bool si_read_long(FILE *stream, long *out, long min_val, long max_val);
 bool si_read_double(FILE *stream, double *out, double min_val, double max_val);


 #ifdef __cplusplus
 }
 #endif
 
 #endif /* SAFE_INPUT_H */
 