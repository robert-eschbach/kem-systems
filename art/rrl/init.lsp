;; Load this file to build RRL under the running Lisp.
;; The directory of this file is the RRL root, so the tree can live anywhere.

;; SBCL no longer provides a USER package. RRL's sources live there, and that
;; package must be distinct from CL-USER so its definitions do not hit the
;; locked COMMON-LISP symbols CL-USER inherits.
(unless (find-package "USER")
  (defpackage "USER" (:use "COMMON-LISP")))

(in-package "USER")

(defvar *rrl-directory*
  (namestring (make-pathname :name nil :type nil :defaults *load-truename*)))
(defvar *code-directory* "code/")
(defvar $example-directory (concatenate 'string *rrl-directory* "induc/"))

(defun rrlload (file)
  (load (concatenate 'string *rrl-directory* *code-directory* file)))

(defun rrl-file-argument ()
  "Return the pathname after -file on the process command line, or NIL."
  #+sbcl
  (let* ((argv sb-ext:*posix-argv*)
         (pos (position "-file" argv :test #'string=)))
    (when (and pos (< (1+ pos) (length argv)))
      (nth (1+ pos) argv)))
  #-sbcl
  nil)

(rrlload "rrl.lsp")
