(in-package 'user)
(require "scpa-load")
; The system should have been loaded
#+lucid (proclaim '(optimize (compilation-speed 0) (speed 3) (safety 1)))
(warn "only partial recompilation")
(let ((*default-pathname-defaults*
         #+(and sun (not sparc) lucid (not lcl3.0))
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sun (not sparc) lcl3.0)
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sparc lucid)
          (pathname "/usr/local/parse-gen/sources/")
         #+apollo
          (pathname "/madlener/rrl/dok-sys/other-things/parser/")
         #+(and sun (not sparc) kcl)
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sparc kcl)
          (pathname "/usr/local/parse-gen/sources/")
         #+(and sparc cmu)
          (pathname "/usr/local/parse-gen/sources/")
         #-(or apollo lucid kcl lcl3.0 (and cmu sparc))
          (pathname "/usr/local/parse-gen/sources/")
      )
     )
  #+cmu (declare (optimize (speed 3) (compilation-speed 0) (space 1)
                           (debug 0) (safety 1)
                 )
        )
  ; #+(and sparc lucid) (declare (optimize (compilation-speed 0) (speed 3)))
  ; inserted 21.8.92 changed to comment 21.8.92
  ; funktioniert leider nicht
  ; #+lucid (report-compiler-options)
  ; inserted 21.8.92 changed to comment 21.8.92 
  (mapc #'(lambda (ai)
            #-(or lucid cmu clisp) (compile-file ai)
            #+cmu (compile-file (merge-pathnames *default-pathname-defaults* ai)
                                :print nil
                  )
	    #+clisp (compile-file (merge-pathnames *default-pathname-defaults* ai))
            #+lucid (compile-file ai :tail-merge t :show-optimizations t)
          )
  '( #+(or clisp kcl cmu) "anpassungen"
     ; inserted 17.8.92
     #-(or kcl cmu lucid) "generalized-anpassungen"
     ; inserted 24.8.92
     #-(or kcl cmu lucid) "cd-patch"
     ; inserted 24.8.92
     "gii4_2"
     ; changed 24.8.92 war "gii4_1"
     ; changed 20.8.92 war "gii3"
     #-kcl "nn-scan-calc"
     ; inserted 24.8.92
      #+kcl "exp-nn-scan-calc"
     ; inserted 24.8.92
     "nn-extra-patch"
     "nn-scan-calc-extras"
     "general-tools"
     "fast-p-grammar1"
     ; changed 14.8.92 war "fast-p-grammar"
                           ; corrected 16.8.92
     "fast-p-grammar-trans"
     "keyword-functions"
     ; inserted 21.8.92 
     "fast-p-grammar-support"
     ; "fast-p-grammar-support-patch1" inserted 14.8.92 removed 21.8.92
     ; "for-vector-fn-tab" removed 21.8.92
     "fast-p"
     ; "fast-p-patch" removed 21.8.92
     "fast-p-little-patch"
     ; inserted 24.8.92
     "fast-p-little-patch1"
     ; inserted 24.8.92
     "fast-p-grammar-tools"
     "fast-p-run"
     ; "environ-patch" removed 21.8.92
     "grammar-reader-scanner" 
     #-kcl "fast-p-grammar-reader-defs1"
     ; inserted 24.8.92
      #+kcl "kcl-fast-p-grammar-reader-defs1"
     ; inserted 24.8.92 
     "fast-p-grammar-reader"
     ; "fast-p-test" removed 21.8.92
     ; "keyword-patch" inserted 14.8.92 removed 21.8.92
     ;"grammar-reader-scanner-def"
     "reducer"
     "scpa-run"
     ; "on-line-patch" inserted 20.8.92 removed 21.8.92
     ; "scpa-on-line-patch" inserted 20.8.92 removed 21.8.92
     "scan-load1"
     "load-fast-p"
     ; "scpa-load"
     ; changed to comment 21.8.92
   )
  )
)
; some changes 16. & 17.8.92
#+lucid (unproclaim '(optimize (compilation-speed 0) (speed 3)))
; inserted 21.8.92
  
; neue File-Version 30.7.92
