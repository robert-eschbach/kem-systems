(in-package 'user)
(require "scpa-load")

;;;(compile 'GRAMMAR-READER-SCANNER)
 
(let ((*default-pathname-defaults*
       (pathname "/usr/local/parse-gen/sources/")
       ))
  (mapc #'(lambda (ai)
	    (compile-file (merge-pathnames *default-pathname-defaults* ai)))
	'("anpassungen"
	  "gii4_2"
	  "scan-load1"
	  "nn-scan-calc"
	  ;;"nn-extra-patch"
	  ;;"nn-scan-calc-extras"
	  "load-fast-p"
	  "general-tools" "fast-p-grammar1"
	  "fast-p-grammar-trans"
	  "keyword-functions" "fast-p-grammar-support"
	  "fast-p" "fast-p-little-patch" "fast-p-little-patch1"
	  "fast-p-grammar-tools"  "fast-p-run"
	  ;;;"/tools/progress/wisent/clisp-system/grammar-reader-scanner.lisp"
	  "fast-p-grammar-reader" "reducer" "scpa-run")))