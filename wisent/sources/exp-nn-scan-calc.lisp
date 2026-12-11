(in-package 'scanner-generator)

(require 'gii)
; moved here 21.8.92

(provide "nn-scanner-generator")
; inserted 22.1.1992  

(use-package 'gii)

(import '(user::* user::+ user::? user::and user::erg1 user::fn
          user::every user::range user::set user::not-set
         ) 
)
; moved here 21.8.92  

(export '(c-get-next-token compile-scanner scan-symdef))
         ; compile-get-next-token herausgenommen 22.1.1992

;(dolist (ai '("*" "+" "?" "AND" "ERG1" "FN" "EVERY" "RANGE" "SET" "NOT-SET"))
;  (intern ai 'user)
;)
; changed to comment 21.8.92
; Behelfsmaessiger Trick, um diversen Namensraumproblemen bei der
; compilierten Version zu entgehen.

(proclaim '(inline get-char-range get-new-scan-node remove-epss find-node-by-number
                   scan-group-nr get-new-scan-node1
           )                     ; inserted 29.7.92
)
; uncommented and modified 22.1.1992

(defstruct scan-node
  "repraesentiert einen node im Zustandsuebergangsdiagramm"
  (nr 0 :type (or number list))
  (terms nil :type list)
  (transes nil :type list)
)

(defmacro trans-sym (trans)
  `(car ,trans)
)

(defmacro trans-to (trans)
  `(cdr ,trans)
) 

(defmacro make-trans (&key (sym nil) (to 0))
  `(cons ,sym ,to)
)

; billiger und schneller als entsprechende Structure (!)   

(defmacro add-trans (from sym to)
  `(push (make-trans :sym ,sym :to (scan-node-nr ,to)) (scan-node-transes ,from))
  ; changed 28.7.92 war 
  ; `(pushnew (make-trans :sym ,sym :to (scan-node-nr ,to)) (scan-node-transes ,from) :test #'equal)
  ; relaxed wegen Reduktion im naechsten Schritt und Zeitgewinn
  ; Diese kleine "Anderung macht top-calc-nea fast 19 mal so schnell
)

;(defun get-char-range (fn &aux erg)
;  (dotimes (ai 256 erg)
;    (when (funcall fn (code-char ai))
;      (push (code-char ai) erg)
;    ) 
;  ) 
;)
; wird zur Zeit nicht mehr benutzt

(defmacro do-char-range ((ai fn &optional (erg nil)) &rest body)
  (let ((aj (gensym)))
   `(let (,ai)
      (dotimes (,aj 256 ,erg)
        (when (funcall ,fn (setq ,ai (code-char ,aj)))
          ,@body
        )
      )
    )
  ) 
)
; new version 28.7.92
 
(defvar *node-set nil)

(defvar *node-num -1)  

(defun get-new-scan-node ()
  (let ((hv (make-scan-node :nr (incf *node-num))))
    (push hv *node-set)
    hv
  ) 
)

(defun get-new-scan-node1 ()
  (make-scan-node :nr (incf *node-num))
)
; new 7.92  

(defun top-calc-nea (expr &aux hv hv1)
  (setq *node-num -1 *node-set nil) 
  (setq hv (get-new-scan-node))
  (setq hv1 (get-new-scan-node))
  (calc-nea expr hv hv1)
  (values hv hv1)
) 

(defun calc-nea (expr start end &aux hv hv1)
  (typecase expr
    (character (add-trans start expr end))
    (list 
      (case (car expr)
        (* (calc-nea (second expr) (setq hv (get-new-scan-node)) (setq hv1 (get-new-scan-node)))
           (add-trans start nil hv) (add-trans hv1 nil end)
           (add-trans hv nil hv1) (add-trans hv1 nil hv)
        )
        (+ (calc-nea (second expr) (setq hv (get-new-scan-node)) (setq hv1 (get-new-scan-node)))
           (add-trans start nil hv) (add-trans hv1 nil end)
           (add-trans hv1 nil hv)
        )
        (? (calc-nea (second expr) start end) (add-trans start nil end))
        (and (setq hv start) (pop expr) 
             (loop
               (if (cdr expr)
                 (progn 
                   (setq hv1 (get-new-scan-node))
                   (calc-nea (pop expr) hv hv1)
                   (setq hv hv1)
                 )
                 (progn (when expr (calc-nea (first expr) hv end))
                        (return)
                 )
               )
             )
        )
        (or (dolist (ai (cdr expr)) (calc-nea ai start end))) 
        ; (or) wird automatisch geskippt
        (erg1 (add-trans start nil end)
              (pushnew (second expr) (scan-node-terms start))
        )
        (fn (do-char-range (ai (second expr)) (add-trans start ai end)))
        (every (do-char-range (ai #'(lambda (ai) (declare (ignore ai)) t))
                 (add-trans start ai end)        ; declare wirkt hier nicht. Warum ?
               )
        )
        (range (unless (characterp (second expr))
                 (error "calc-nea>> error in definition source:~%~s should be a character in ~s."
                   (second expr) expr
                 )
               )
               (unless (characterp (third expr))
                 (error "calc-nea>> error in definition source:~%~s should be a character in ~s."
                   (third expr) expr
                 )
               )
               (do-char-range
                 (ai #'(lambda (ai)
                         (and (char<= (second expr) ai) (char>= (third expr) ai))
                       )
                 )
                 (add-trans start ai end)
               )
        )
        (set (unless (listp (second expr))
               (error "calc-nea>> error in definition source:~%~s should be a list in ~s" 
                 (second expr) expr
               )
             )
             (dolist (ai (second expr)) 
               (if (characterp ai)
                 (add-trans start ai end) 
                 (warn "calc-nea>> error in definition source:~%~s should be a character in ~s. Skipping"
                   ai expr
                 )
               )
             )
        )
        (not-set (unless (listp (second expr))
                   (error "calc-nea>> error in definition source:~%~s should be a list in ~s"
                     (second expr) expr
                   )
                 )
                 (do-char-range (ai #'(lambda (ai) (not (member ai (second expr)))))
                   (add-trans start ai end)
                 )
        )
        (t (warn "calc-nea>> error in definition source:~%~s is an incorrect expression. Skipping" expr))
      )
    )
    (t (warn "calc-nea>> error in definition source:~%~s is an incorrect expression. Skipping" expr)) 
  ) 
)
; new version 29.7.92

(defun find-node-by-number (nr nodes)
  (dolist (ai nodes (error "node nr ~a not found." nr))
    (when (= nr (scan-node-nr ai)) (return ai))
  ) 
)
; moved in local position

(defvar *epss-hash-tab (make-hash-table :test #'equal))

(defun remove-epss (node-set &aux (epss-hash-tab (clrhash *epss-hash-tab)))
  (dolist (ai node-set)
    (remove-eps ai node-set (clrhash epss-hash-tab))
  ) 
)
; new version 27.7.92
; moved in local position 27.7.92         

(defun remove-eps (node node-set epss-hash-tab 
                   &aux erg listen bekannte_node-nrs act-node
                  ) 
  (push (scan-node-nr node) bekannte_node-nrs)
  (push (scan-node-transes node) listen)
  (loop
   (dolist (ai (pop listen))
    (if (trans-sym ai)
      (unless (gethash ai epss-hash-tab)
        (push ai erg) (setf (gethash ai epss-hash-tab) t)
      )
      (unless (member (trans-to ai) bekannte_node-nrs)
        (setq act-node (find-node-by-number (trans-to ai) node-set))
        (push (scan-node-transes act-node) listen)
        (push (trans-to ai) bekannte_node-nrs)
        (setf (scan-node-terms node) 
          (union (scan-node-terms node) (scan-node-terms act-node))
        )
      ) 
    ) 
   )
   (unless listen (return))
  )
  (setf (scan-node-transes node) erg)
)
; new version 27.7.92
; die neue Version scheint korrekt zu sein und ist ueber 10 mal (!) schneller
; wie die alte

; comment removed 29.7.92

(defvar *known-hash-tab (make-hash-table :test #'equal))
(defvar *dea-hash-tab (make-hash-table))

(defun calc-dea (node-set &aux (new-node-nrs (list 0)) erg actual-node 
                               (dea-hash-tab (clrhash *dea-hash-tab)) hv
                               (known-hash-tab (clrhash *known-hash-tab))
                )
  (setf (gethash 0 known-hash-tab) t)
  (loop 
    (unless new-node-nrs (return erg))
    (setq actual-node
      (if (numberp (car new-node-nrs))
        (find-node-by-number (pop new-node-nrs) node-set)
        (mix-node-by-number (pop new-node-nrs) node-set)
      )
    )
    (clrhash dea-hash-tab)
    (dolist (ai (scan-node-transes actual-node))
      (setf (gethash (trans-sym ai) dea-hash-tab)
        (if (setq hv (gethash (trans-sym ai) dea-hash-tab))
          (if (listp (trans-to ai))
            (union (if (listp hv) hv (list hv)) (trans-to ai) :test #'=)
            (adjoin (trans-to ai) (if (listp hv) hv (list hv)) :test #'=)
          )
          (trans-to ai)
        )
      ) 
    )
    (setf (scan-node-transes actual-node) nil)
    (maphash #'(lambda (key val)
                 (when (listp val)
                   (setq val (if (cdr val) (sort val #'<) (car val)))
                 )
                 (unless (gethash val known-hash-tab)
                   (push val new-node-nrs)
                   (setf (gethash val known-hash-tab) t)
                 )
                 (push (make-trans :sym key :to val) (scan-node-transes actual-node))
               )
             dea-hash-tab
    )
    (push actual-node erg)
  )
)
; new version 30.7.92

(defun mix-node-by-number (numbers node-set &aux new-node hv)
  (setq new-node (get-new-scan-node1))
                  ; changed 28.7.92 war get-new-scan-node
  (setf (scan-node-nr new-node) numbers) ; evtl. weglassen
  (dolist (ai numbers new-node)
    (setq hv (find-node-by-number ai node-set))
    (setf (scan-node-terms new-node) (union (scan-node-terms new-node) (scan-node-terms hv)))
    (setf (scan-node-transes new-node) (append (scan-node-transes new-node) (scan-node-transes hv)))
  )
)

(defvar *ren-scan-hash-tab (make-hash-table :test #'equal)) 

(defun rename-scan-states (node-set &aux act-zahl (ren-hash-tab (clrhash *ren-scan-hash-tab)))
  (setq act-zahl (length node-set))
  (setf (gethash 0 ren-hash-tab) 0)
  (dolist (ai node-set)
    (unless (and (numberp (scan-node-nr ai)) (zerop (scan-node-nr ai)))
      (setf (gethash (scan-node-nr ai) ren-hash-tab) (decf act-zahl))
    ) 
  )
  (dolist (ai node-set) 
    (setf (scan-node-nr ai) (gethash (scan-node-nr ai) ren-hash-tab))
    (dolist (aj (scan-node-transes ai))
      (setf (trans-to aj) (gethash (trans-to aj) ren-hash-tab))
    )
  )
)
; new version 29.7.92  

(defun a_gstring (obj)
  (typecase obj
    (symbol (symbol-name obj))
    (character (make-string 1 :initial-element obj)) 
    (string obj)
    (t (write-to-string obj))
  ) 
)
; new version 29.7.92

(defun opt-dea (node-set &aux node-alist node-group-list new-list hv)
  (dolist (ai node-set)
    (when (cdr (scan-node-terms ai))
     (setf (scan-node-terms ai) 
      (sort (copy-list (scan-node-terms ai))
            ; corrected 6.5.1992 war (scan-node-terms ai) 
            #'(lambda (aj ak) (string< (a_gstring aj) (a_gstring ak)))
      )
      ; auch diese Aenderung des sort-Ausdrucks wurde aufgrund der destruktiven Natur
      ; von sort notwendig (Fehler waren durch Seiteneffekte aufgetreten)
     )
    )
    ; new when 7.5.92
    (setf (scan-node-transes ai) 
      (sort (scan-node-transes ai) 
            #'(lambda (aj ak) (char<= (trans-sym aj) (trans-sym ak)))
      )     ; changed 29.7.92 war #'(lambda (aj ak) (string< (a_gstring (trans-sym aj)) (a_gstring (trans-sym ak))))
    ) 
    (if (setq hv (assoc (scan-node-terms ai) node-alist :test #'equal))
      (push ai (cdr hv))                                ; inserted 7.5.92 keine identischen Listen mehr
      (push (list (scan-node-terms ai) ai) node-alist)
    ) 
  )
  (setq node-group-list (mapcar #'cdr node-alist))
  ;(toplpr node-group-list)
  (let (act-list akk)
  (loop
  (setq new-list nil)
  (dolist (ai node-group-list) 
    (setq act-list nil)
    (dolist (aj ai)
      ;(format t "ai: ~a~%aj:~a~%act-list:~a~%" ai aj act-list)
      (dolist (ak act-list (push (list aj) act-list))
        (setq akk (first ak))
        ;(format t "ak:~a~%" ak)
        (when (and (= (length (scan-node-transes aj)) (length (scan-node-transes akk)))
                   (every #'(lambda (al am)
                              (and (char= (trans-sym al) (trans-sym am))
                                   ; inserted 29.7.92 after an insertion in exp-nn-scan-patch from 7.5.1992
                                   ; slightely changed eql -> char= 29.7.92
                                   ; it seemes that this is missing
                                   ; and only by accident there occured no error until now
                                   (or (= (trans-to al) (trans-to am))
                                       (eq (scan-group-by-number (trans-to al) node-group-list)
                                           (scan-group-by-number (trans-to am) node-group-list)
                                       )
                                   )
                                   ; changed 12.1.1992
                                   ; this combined test may result in better performance than the
                                   ; pure scan-group-by-number test
                              )
                              ; and new 29.7.92
                            )
                          (scan-node-transes aj) 
                          (scan-node-transes akk)
                   ) 
              )
              (nconc ak (list aj))
              (return)
        ) 
      ) 
    )
    (setq new-list (nconc new-list act-list))
  ) 
  (when (= (length new-list) (length node-group-list)) (return new-list))
  (setq node-group-list new-list)
  )
  )
  (rename-scan-states-by-group node-set new-list)
)
; from nn-scan-patch

;(defun node-nr-in-scan-group (nr node-group)
;  (dolist (ai node-group nil) 
;    (when (= nr (scan-node-nr ai)) (return t))
;  )
;)
; aus exp-nn-scan-patch
; wird aktuell nicht benutzt

(defun scan-group-by-number (nr node-group-list)
  (dolist (node-group node-group-list (error "node nr ~a not found." nr))
    (dolist (ai node-group) 
      (when (= nr (scan-node-nr ai)) (return-from scan-group-by-number node-group))
    ) 
  )
)
; reformatted 29.7.92

(defun scan-group-nr (nr node-group-list)
  (scan-node-nr (first (scan-group-by-number nr node-group-list)))
)

(defvar *ren-stat-hash-tab (make-hash-table))

(defun rename-scan-states-by-group (node-set node-group-list &aux erg (ren-hash-tab (clrhash *ren-stat-hash-tab)))
  (dolist (ai node-set)
    (setf (gethash (scan-node-nr ai) ren-hash-tab) (scan-group-nr (scan-node-nr ai) node-group-list))
  )
  (dolist (ai node-set erg)
    (when (= (scan-node-nr ai) (gethash (scan-node-nr ai) ren-hash-tab)) 
          ; testet ob der scan-node der Vertreter seiner node-gruppe ist
      (dolist (aj (scan-node-transes ai))
        (setf (trans-to aj) (gethash (trans-to aj) ren-hash-tab))
      )
      (push ai erg)
    )
  )
)
; new version 29.7.92

(defun toplpr (arg)
  (dolist (ai arg) (write ai) (terpri))
)                  ; changed 5.5.92 war (princ ai)
; reformatted 5.5.1992

(defun a-list-to-vector (a-list &aux (max 0) (erg nil))
  (typecase a-list
    (list
      (dolist (ai a-list)
        (unless (and (integerp (car ai)) (>= (car ai) 0))
          (error "a-list-to-vector>> incorrect entry ~a in a-list" ai)
        )
        (when (> (car ai) max) (setq max (car ai)))
      )
      (setq erg (make-array (list (1+ max)) :initial-element nil))
                                            ; wegen cmu
      ; initial-contents nil wird vorausgesetzt
      ; war in cmu aber nicht so :-)
      (dolist (ai a-list erg)
        (setf (svref erg (car ai)) (cdr ai))
      )
    )
    (t (error "a-list-to-vector>> ~a isn't a a-list" a-list))
  )   
)
; new 16.8.92

(defun compile-get-next-token (node-set &key (scanner-name 'c-get-next-token) 
                                        sort sort-list pure-symbolic-nodes
                              )
  (let ((term-tab
          (a-list-to-vector
           (mapcar #'(lambda (ai) 
                       (cons (scan-node-nr ai) 
                             (prepare-a-state-term (scan-node-terms ai)
                               :sort sort :sort-list sort-list :pure-symbolic-nodes pure-symbolic-nodes
                             )
                       )  
                     )
                   node-set
           )
          )
          ; a-list-to-vector frame inserted 16.8.92
         ) 
         (state-tab (intra-reduce-state-tab (calc-state-tab node-set)))
        )
  `(progn 
   (setf (get ',scanner-name 'scan-tab-ar) ,state-tab)
   (let ((tab-ar (get ',scanner-name 'scan-tab-ar)) entry)
     (dotimes (ai (length tab-ar))
                  ; corrected 21.7.92
       (when (consp (setq entry (svref tab-ar ai)))
         (setf (svref tab-ar ai) (svref tab-ar (car entry)))
       )
     )
   )
   (defun ,scanner-name (input &aux next-state (hv nil) (last-success-state-t nil) set-back-val 
                                    (tab-ar (get ',scanner-name 'scan-tab-ar))
                        )
    ; input sollte ein input-state sein                                       
    (setq next-state 0)
    (loop
      (when (setq hv (svref ,term-tab next-state))
                     ; changed 16.8.92 war (cdr (assoc next-state ',term-tab)))
        (setq last-success-state-t hv set-back-val (get-input-set-back-val input))
      )           
      (unless (input-left1 input)
        (return 
          (if hv
            (values hv (get-input-act-str input) input)
            (if last-success-state-t
              (progn (set-input-back input set-back-val)
                     (values last-success-state-t (get-input-act-str input) input)
              ) 
              (values nil (get-input-act-str input) input 'no-term-node-fail)
            )
          ) 
        )
      )
      (if (vectorp (setq next-state (svref tab-ar next-state)))
        (setq next-state (svref next-state (char-code (input-pop1 input))))
        (input-pop1 input)
      )
      (unless next-state
        (return 
          (if last-success-state-t
            (progn (set-input-back input set-back-val)
                   (values last-success-state-t (get-input-act-str input) input)
            ) 
            (values nil (get-input-act-str input) input 'no-succesor-node)
          )
        ) 
      )
    ) 
   )
   ) 
  )
)
; urspruenglich aus scan-compile1.lisp, aber stark modifiziert
; new version 19.7.92
; aus nn-compiler 22.7.92    

(defun intra-reduce-state-tab (tab &aux (erg nil) hv (count 0) pos)
  (loop
    (unless tab
      (return `(make-array '(,(length erg))
                 :initial-contents (list ,@(nreverse erg))
               )
              ; oder auch:
              ;(list 'make-array (list 'quote (list (length erg)))
              ;   :initial-contents (cons 'list (nreverse erg))
              ;)
              ; Alternative: (list 'apply #'vector (cons 'list (nreverse erg)))
              ;              bzw. `(apply #'vector (list ,@(nreverse erg)))
              ; Achtung: (make-array (list (length erg))
              ;              :initial-contents (nreverse erg)
              ;          )
              ; liefert aus unerfindlichen Gr"unden einen inkorrekten Scanner
      )
    )
    (setq hv (pop tab)) (incf count)
    (if (all-same-sym hv)
      (push (car hv) erg)
      (if (setq pos (position hv tab :test #'equal :from-end t))
        (push `(quote (,(+ count pos))) erg)
        (push (make-array '(256) :initial-contents hv) erg)
      )
    )
  )
)
; new version 15.8.92
; Diese Version nutzt insbesondere
; (let ((*print-array* t)) (pprint scanner file-stream)) in compile-scanner
; aus nn-compiler 22.7.92

(defun all-same-sym (list &key (test #'eql) &aux hv)
  (when list
    (setq hv (car list))
    (dolist (ai (cdr list) t)
      (unless (funcall test hv ai) (return nil))
    )
  )
)
; aus nn-compiler 22.7.92 

(defun prepare-a-state-term (state-term &key sort sort-list pure-symbolic-nodes)    
  (if (listp state-term)
    (if (cdr state-term)
      (progn 
        (when sort 
          (setq state-term
            (sort (copy-list state-term)
                  ; changed 5.5.92 war state-term
              #'(lambda (ai aj) (< (position ai sort-list) (position aj sort-list)))
            )
            ; sort ohne copy-list ist DESTRUKTIV !!!
          )
        )
        (when pure-symbolic-nodes (setq state-term (car state-term))) 
        state-term
      )
      (car state-term)
    ) 
    ; (progn
    ;   (unless (or (symbolp state-term) (numberp state-term) (characterp state-term)) 
    ;     (warn "prepare-a-state-term>> ~a is neither a symbol nor a number nor a character." state-term)
    ;   )
    state-term
    ; )
    ; currently accepts all types of state-terms 
  )
)
; new version 5.5.1992  
; uebernommen aus scan-compile1.lisp und nachtraeglich leicht modifiziert

(defun calc-state-tab (node-set &aux erg erg1)
  (dotimes (ai (length node-set))
    (setq erg (make-list 256))
    (dolist (ak (scan-node-transes (find-node-by-number ai node-set)))
      (setf (nth (char-code (trans-sym ak)) erg) (trans-to ak))
    ) 
    (push erg erg1)
  ) 
  (nreverse erg1)
) 

(defun make-opt-scan-net (expr &key trace-mode talk)
                                              ; default-term removed 19.7.92  
  "liefert fuer den regulaeren Ausdruck expreinen optimalen endl. Automaten"
  (let ()
    (when talk (format t "calculating NEA..."))
    (top-calc-nea expr) 
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%NEA:~%~%") (toplpr *node-set))
    (when talk (format t "removing empty transitions..."))
    (remove-epss *node-set) 
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%new node set:~%~%") (toplpr *node-set))
    (when talk (format t "calculating DEA..."))
    (setq *node-set (calc-dea *node-set))
    (rename-scan-states *node-set)  
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%DEA:~%~%")  (toplpr *node-set))
    (when talk (format t "calculating optimized DEA..."))
    (setq *node-set (opt-dea *node-set))
    (rename-scan-states *node-set)   
    (when talk (format t "done~%"))    
    (when trace-mode (format t "~%Optimized DEA:~%~%") (toplpr *node-set))
    *node-set
  )
) 

(defun calc-sort-list (expr)
  (if (and (listp expr) expr)
      (case (car expr) 
        ((* + ?) (calc-sort-list (second expr)))  
        ((and or) (mapcan #'calc-sort-list (cdr expr))) 
        (user::erg (cons (second expr) (calc-sort-list (third expr)))) 
        (erg1 (list (second expr)))
        ((fn every range set not-set) nil)
        (t (error "unknown scan-expr ~a" expr))  
      )
      nil
  )
)
; so uebernommen aus scan-compile1.lisp

(defun compile-scanner (expr &key (scanner-name 'c-get-next-token) (sort t) pure-symbolic-nodes 
                                                                            ; changed 9.4.1991 default war t
                                  trace-mode talk really-compile really-define
                                            ; default-term removed 19.7.92
                                  write-to (package 'user)     provide              (compile-file nil)
                                           ; inserted 9.4.1991 ; inserted 9.4.1991  ; inserted 10.4.1991
                                  (compile-options nil)   
                                  ; inserted 10.4.1991
                             &aux sort-list opt-dea scanner
                       )
  (when sort 
    (when talk (format t "calculating sorted lex-terms list..."))
    (setq sort-list (calc-sort-list expr))  
    (when talk (format t "done~%"))   
  )
  (setq opt-dea
    (make-opt-scan-net expr :trace-mode trace-mode :talk talk)
  )                                               ; :default-term default-term removed 19.7.92
  (when talk (format t "calculating lispfunction for scanner..."))
  (setq scanner 
    (compile-get-next-token opt-dea 
      :scanner-name scanner-name :sort sort :sort-list sort-list :pure-symbolic-nodes pure-symbolic-nodes
    )
  ) 
  (when talk (format t "done~%"))   
  (when really-define 
    (when talk (format t "evaluating lisp-defun..."))
    (eval scanner)  
    (when talk (format t "done~%")) 
    (when really-compile 
      (when talk (format t "compiling lisp function..."))
      (compile scanner-name) 
      (when talk (format t "done~%")) 
    )
  ) 
  (if (and write-to   
        (or (not (probe-file write-to))
            (y-or-n-p (format nil "file ~a already exists. Overwrite?" write-to))
        )
      ) 
    (progn 
      (when talk (format t "start writing scanner ~a to ~a..." scanner-name write-to))
      (with-open-file (file-stream write-to :direction :output) 
        (if (symbolp package)
          (format file-stream "~a~%" `(in-package ',package))  
          (progn (warn "package-definition ~s should have been a symbol" package) 
                 (setq compile-file nil) 
          )
        ) ; changed 10.4.1991
        ; inserted 9.4.1991  
        (when provide 
         (terpri)  
         ; inserted 7.5.1991
         (if (symbolp provide)
          (format file-stream "~a~%" `(provide ',provide)) 
          (if (stringp provide)  
            (format file-stream "~s~%" `(provide ,provide))  
                                                 ; corrected 7.5.1991
            (progn (warn "provide-definition ~s should have been a symbol or a string" provide) 
                   (setq compile-file nil) 
            )
          ) ; changed 10.4.1991 
         ) 
         ; changed 7.5.1991
        )
        ; inserted 9.4.1991
        (let ((*print-array* t))
          (pprint scanner file-stream)
        )
        ; let frame inserted 15.8.92
        (terpri file-stream)
        ; inserted 5.5.1992
      )  
      (when talk (format t "done~%"))  
      (when compile-file    
        (apply #'compile-file (cons write-to compile-options))
      ) 
      ; inserted 10.4.1991
      scanner-name 
    ) 
    (if really-define scanner-name scanner)
  ) 
)
; so uebernommen aus scan-compile1.lisp

(defun scan-symdef (scan-sym-def &optional help-defs)
  "transformiert eine scan-sym-def in eine extern-scan-expr"
  (let (base erg)
    (dolist (ai scan-sym-def)
      (when (characterp ai) (setq ai (cons ai ai)))
      ; inserted 1.3.1992
      (unless (consp ai) (error "~a is not a symbol-definition-construct." ai))
      ; inserted 1.3.1992
      (push (cons (car ai) (transform-single-symdef (cdr ai) base)) base)
    )
    (dolist (ai base)
      (unless (member (car ai) help-defs)
        (push (list 'and (cdr ai) (list 'erg1 (car ai))) erg)
      )
    )
    `(or ,@erg)
  )
)
; 22.1.1992 uebernommen von scan-n

(defun transform-single-symdef (expr base &aux hv)
  "unterstuetzt scan-symdef"              ; inserted 17.5.1991
  (if (symbolp expr)
   (progn
     (setq hv (assoc expr base))
     (unless hv (error "~a is not defined or used before defined" expr))
     (cdr hv)
   )
   (if (characterp expr) expr
    (if (listp expr)
     (case (car expr)
      ((* + ?) (list (first expr) (transform-single-symdef (second expr) base)))
      ((and or) (cons (first expr) (mapcar #'(lambda (ai) (transform-single-symdef ai base)) (cdr expr))))
      ((erg1 every range set not-set fn) expr)
      (user::erg (error "Sorry, erg is not supported anymore. Use erg1 instead."))
      (t (error "unknown expression functor ~a in ~a." (car expr) expr))
     )
    )
   )
  )
)
; 22.1.1992 leicht modifiziert uebernommen von scan-n


