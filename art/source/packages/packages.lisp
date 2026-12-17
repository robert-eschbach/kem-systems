(in-package "COMMON-LISP-USER")

(defpackage "FAST-PARSER" (:use "COMMON-LISP"))
(defpackage "SCANNER-GENERATOR" (:use "COMMON-LISP"))
(defpackage "GII" (:use "COMMON-LISP"))

(defpackage "COMPILE-ASF"
  (:export "COMPILE-ASF" "XRRL" "MODID2SPECIDENT" "RENAMING" "PARSE" "XVI" "EMACS"
	   "SET-SPEC-DIR!")
  (:use "FAST-PARSER" "SCANNER-GENERATOR" "GII" "COMMON-LISP"))

(defpackage "SAVE-RRL"
  (:export "SAVE-RRL")
  (:import-from "COMPILE-ASF" "MODID2SPECIDENT" "RENAMING" "PARSE")
  (:use "COMMON-LISP"))

(defpackage "ART"
  (:export "ART" "SAVE-RRL" "COMPILE-ASF" "XRRL" "XVI" "EMACS" "SET-SPEC-DIR!")
  (:use "SAVE-RRL" "COMPILE-ASF" "COMMON-LISP"))

;; ART's entry points are used from CL-USER. Do not redefine CL-USER:
;; SBCL has no EXTENSIONS package, and CL-USER already uses its own
;; implementation packages.
(use-package "ART" "COMMON-LISP-USER")

