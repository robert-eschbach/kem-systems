;; Load save-rrl without the ASF compiler or the external SCAPA parser.
;; The main function SAVE-RRL still calls COMPILE-ASF:PARSE and
;; COMPILE-ASF:RENAMING when an .asf file must be read.

(in-package "COMMON-LISP-USER")

(defvar *save-rrl-root*
  (make-pathname :name nil :type nil
                 :defaults (merge-pathnames
                            (make-pathname :directory '(:relative :up))
                            *load-truename*)))

(load (merge-pathnames "source/packages/packages.lisp" *save-rrl-root*))

(dolist (file '("save-rrl"
                "spec-macros"
                "spec"
                "globals"
                "log-parser"
                "spec-parser"
                "asf-parser"
                "compute-difference"
                "print-asf-file"))
  (load (merge-pathnames (concatenate 'string "source/save-rrl/" file ".lisp")
                         *save-rrl-root*)))

(format t "~&save-rrl loaded from ~A~%" *save-rrl-root*)
