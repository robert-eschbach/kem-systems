(in-package 'fast-parser)

(defvar *calc-determin-tab1 (make-hash-table :test #'equal))

(defvar *calc-determin-tab2 (make-hash-table :test #'equal))

(defun calc-determin-st+ac-list (st+ac-list)  
  "berechnen der deterministischen st+ac-list ausgehend von state 0"
  (let ((act-state 0) state-stack act-st+ac action-tab 
        (states-bisher-tab (clrhash *calc-determin-tab1))
        (erg-tab (clrhash *calc-determin-tab2))
       )
   (setf (gethash 0 states-bisher-tab) t)
   (loop  
    (push (setq act-st+ac (calc-compact-st+ac (get-st+ac act-state st+ac-list)))
          action-tab
    )
    (dolist (ai (states-in act-st+ac erg-tab))
      (unless (gethash ai states-bisher-tab)
        (setf (gethash ai states-bisher-tab) t)
        (push ai state-stack)
      )
    ) 
    (unless state-stack (return (nreverse action-tab)))
    (setq act-state (pop state-stack))
   )
  ) 
)
; new version 21.8.92b (kleine "Anderungen)
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defvar *zust-reducer-tab1 (make-hash-table :test #'equal))

(defvar *zust-reducer-tab2 (make-hash-table :test #'equal))

(defun simple-zust-reducer (action-tab &aux (tp-tab (clrhash *zust-reducer-tab1))
                                                    ; changed 21.8.92 war (make-hash-table :test #'equal) 
                                            (tr-tab (clrhash *zust-reducer-tab2))
                                                    ; changed 21.8.92 war (make-hash-table :test #'equal)
                                            hv (flag nil) (erg nil)
                           )
  "versucht die Zahl der Zustaende in der action-tab zu minimieren"
  (when (setq hv (assoc 0 action-tab))
    (setq action-tab (cons hv (delete hv action-tab :count 1)))
  )
  (dolist (ai action-tab)
    (multiple-value-bind (val found)
                         ; corrected 11.8.92
      (gethash (cdr ai) tp-tab)
      (if found
        (progn 
          (setf (gethash (car ai) tr-tab) val)
          (setq flag t)
        )
        (progn
          (setf (gethash (cdr ai) tp-tab) (car ai))
          (setf (gethash (car ai) tr-tab) (car ai))
          (push ai erg)
        )
      )
    )
  )
  (if flag 
    (simple-state-rename (nreverse erg) tr-tab)
    (nreverse erg)
  )
)
; Vorsicht destruktiv
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defvar *simple-state-rename-tab (make-hash-table :test #'equal))
                                                  ; evtl. unnoetig

(defun simple-state-rename (action-tab &optional (tr-tab nil) &aux (state-count 0))
  "benennt states mit natuerlichen Zahlen"
  (unless tr-tab 
    (setq tr-tab (clrhash *simple-state-rename-tab))
                 ; changed 21.8.92 war (make-hash-table :test #'equal)
    (setf (gethash 0 tr-tab) 0)
    (dolist (ai action-tab) 
      (unless (and (integerp (car ai)) (zerop (car ai)))
        (setf (gethash (car ai) tr-tab) (incf state-count))
      )
    )
  )
  (mapcar
    #'(lambda (ai)
        (cons (gethash (car ai) tr-tab)
          (mapcar #'(lambda (ak) 
                      (case (length ak)  
                        (2 (setf (second ak) (gethash (second ak) tr-tab)))
                        (3 (dolist (aj (third ak))
                             (when (= (length aj) 2)
                               (setf (second aj) (gethash (second aj) tr-tab))
                             )
                           )
                        )
                      )
                      ak
                    )
                  (cdr ai)
          )
        )
      )
    action-tab
  )
)
