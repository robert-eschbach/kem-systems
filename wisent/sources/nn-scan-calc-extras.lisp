; (in-package 'scanner-generator)
(in-package 'fast-parser)

(require 'gii)   

(use-package 'gii)

(require "nn-scanner-generator")

(require "nn-extra-patch")
; inserted 30.7.92

(require 'fast-parser-runtime-support)

(import '(scanner-generator::SCAN-NODE-NR
          scanner-generator::scan-node-terms scanner-generator::SCAN-NODE-TRANSES
          scanner-generator::TRANS-SYM scanner-generator::TRANS-TO
         )
)

(export '(hdea-scan hnea-scan nea-scan dea-scan general-scan))
; inserted 30.7.92

(defun general-find-node (nr nodes)
  (dolist (ai nodes (error "node nr ~a not found." nr))
    (when (equal nr (scan-node-nr ai)) (return ai))
  ) 
)

(defun hdea-scan (input &optional (state-tab scanner-generator::*node-set) (default-term nil)
                  &aux next-state-nr (last-success-terms default-term) (set-back-val nil) ; act-str hv
                       (act-node (general-find-node 0 state-tab))
                 )
    "scannt innerhalb general-scan mit dea state-tab input-obj input"
    ; input sollte ein input-state sein
    ;(when (input-left1 input)
    ;  (setq hv (get-input-set-back-val input))
    ;  (input-pop1 input)
    ;  (setq set-back-val (get-input-set-back-val input))
    ;  (set-input-back input hv)
    ;)
    ; damit dieses "statt einfach" funktioniert
    (loop           
      (unless (input-left1 input)
        (return
          (if (scan-node-terms act-node)
            (values (scan-node-terms act-node) (get-input-act-str input) input)
            (if last-success-terms
              (progn (when set-back-val (set-input-back input set-back-val))
                     (values last-success-terms (get-input-act-str input) input)
              )
              ;(progn (setq act-str (get-input-act-str input))
              ;       (when set-back-val (set-input-back input set-back-val)) 
              ;       (values nil act-str input 'no-term-node-fail)
              ;)
              ; statt einfach 
              (values nil (get-input-act-str input) input 'no-term-node-fail)
            )
            ; bug-correction, war (values nil (get-input-act-str input) input 'no-term-node-fail)
          )
        )
      )
      (setq next-state-nr 
        (cdr (find (input-pop1 input) (scan-node-transes act-node) 
               :test #'char= :key #'(lambda (ai) (trans-sym ai))
             )
        )
      )
      (unless next-state-nr
        (return 
          (if last-success-terms
            (progn (when set-back-val (set-input-back input set-back-val))
                   (values last-success-terms (get-input-act-str input) input)
            )
            ;(progn (setq act-str (get-input-act-str input))
            ;       (when set-back-val (set-input-back input set-back-val)) 
            ;       (values nil act-str input 'no-succesor-node)
            ;)
            ; statt einfach
            (values nil (get-input-act-str input) input 'no-succesor-node)
          ) 
        ) 
      )
      (when (scan-node-terms (setq act-node (general-find-node next-state-nr state-tab)))
         (setq last-success-terms (scan-node-terms act-node)
               set-back-val (get-input-set-back-val input)
         )
      ) 
    ) 
)

(defun node-eps-set (node node-set &aux listen known-nodes act-node) 
  (push node known-nodes)
  (push (scan-node-transes node) listen)
  (loop
    (dolist (ai (pop listen))
      (unless (or (trans-sym ai)
                  (member (trans-to ai) known-nodes :test #'equal :key #'scan-node-nr)
              )
        (setq act-node (general-find-node (trans-to ai) node-set))
        (push (scan-node-transes act-node) listen)
        (push act-node known-nodes)
      ) 
    )
    (unless listen (return known-nodes))
  )
)

(defun node-set-terms (node-set)
  (when node-set
    (reduce #'union (mapcar #'scan-node-terms node-set))
  )
)

(defun hnea-scan (input &optional (state-tab scanner-generator::*node-set) (default-term nil)
                  &aux (last-success-terms default-term) set-back-val terms
                       (act-node-set (node-eps-set (general-find-node 0 state-tab) state-tab))
                       next-state-nrs act-char next-node
                 )
    "scannt innerhalb general-scan mit nea oder dea state-tab input-obj input"
    ; input sollte ein input-state sein
    (loop           
      (unless (input-left1 input)
        (return
          (if (setq terms (node-set-terms act-node-set))
            (values terms        (get-input-act-str input) input)
            (if last-success-terms
              (progn (when set-back-val (set-input-back input set-back-val))
                     (return (values last-success-terms (get-input-act-str input) input))
              ) 
              (values nil (get-input-act-str input) input 'no-term-node-fail)
            )
            ; bug-correction, war (values nil (get-input-act-str input) input 'no-term-node-fail)
          )
        )
      )
      (setq act-char (input-pop1 input) next-state-nrs nil)
      (dolist (ai act-node-set)
        (dolist (aj (scan-node-transes ai))
          (when (equal act-char (trans-sym aj))
            (pushnew (trans-to aj) next-state-nrs :test #'equal)
          ) 
        ) 
      )
      (unless next-state-nrs 
        (if last-success-terms
          (progn (when set-back-val (set-input-back input set-back-val))
                 (return (values last-success-terms (get-input-act-str input) input))
          ) 
          (return (values nil (get-input-act-str input) input 'no-succesor-node))
        ) 
      )
      (setq act-node-set nil)
      (dolist (ai next-state-nrs)
        (when (setq next-node (general-find-node ai state-tab))
          (dolist (ai (node-eps-set next-node state-tab))
            (pushnew ai act-node-set)
          )
        ) 
      )
      (when (setq terms (node-set-terms act-node-set))
         (setq last-success-terms terms
               set-back-val (get-input-set-back-val input)
         )
      ) 
    ) 
)

(defun nea-scan (inp-object &optional (state-tab scanner-generator::*node-set)
                &key (grammar (opt-val *default-grammar nil)) 
                     (ignore-val (if grammar (get-ignore-val grammar) 'ignore))
                     (trace-mode t) (no-ignore t) default-term
                     (token-fn-tab (when grammar (get-token-fn-tab grammar)))
                     talk (token-info-step 200) token-info
                )
  (general-scan inp-object 
    :ignore-val ignore-val :trace-mode trace-mode
    :token-fn-tab token-fn-tab :no-ignore no-ignore
    :talk talk :token-info-step token-info-step :token-info token-info
    :scanner #'(lambda (input) (hnea-scan input state-tab default-term))
  )
)

(defun dea-scan (inp-object &optional (state-tab scanner-generator::*node-set) 
             &key (grammar (opt-val *default-grammar nil)) 
                  (ignore-val (if grammar (get-ignore-val grammar) 'ignore))
                  (trace-mode t) (no-ignore t) default-term
                  (token-fn-tab (when grammar (get-token-fn-tab grammar)))
                  talk (token-info-step 200) token-info
                )
  (general-scan inp-object
    :ignore-val ignore-val :trace-mode trace-mode
    :token-fn-tab token-fn-tab :no-ignore no-ignore
    :talk talk :token-info-step token-info-step :token-info token-info
    :scanner #'(lambda (input) (hdea-scan input state-tab default-term))
  )
)

(defun general-scan
 (inp-object &key (grammar (opt-val *default-grammar nil)) 
                  (ignore-val (if grammar (get-ignore-val grammar) 'ignore))
                  (trace-mode t) (no-ignore t) (raw-mode nil) 
                  (token-fn-tab (when grammar (get-token-fn-tab grammar)))
                  (scanner (if grammar (get-scanner grammar) (find-symbol 'C-GET-NEXT-TOKEN)))
                  talk (token-info-step 200) token-info 
             &aux inp-state act-token (parse-error nil) (token-count 0) (lexical-error nil) 
 )
 "scannt das Inputobjekt inp-object gemaess angegebenen scanner" 
 (when (and raw-mode (eq ignore-val 'ignore))  (setq ignore-val nil))
 ; korrekt ?
 (when no-ignore (setq ignore-val (gensym)))
 (with-input-from (inp-state inp-object)
  (loop 
   (multiple-value-setq (act-token inp-state lexical-error)
     (if raw-mode
         (get-next-primitive-token inp-state ignore-val)
         (cc-get-next-token inp-state ignore-val scanner) 
     )                                          
   )
   (setq parse-error (or lexical-error parse-error))    
   (when token-fn-tab
     (setq act-token
       (valuate-token act-token token-fn-tab token-info) 
     )
   )
   (when talk 
     (incf token-count)
     (when (zerop (mod token-count token-info-step))
       (when parse-error (terpri))  (format t "~a..." token-count)
     )
   )
   (if trace-mode (print-token act-token trace-mode))
   (unless (token-type act-token)
     (return-from general-scan       
       (if parse-error 'parse-error (values (token-val act-token) act-token))
     )                                ; evtl. "andern  
   )
  ) 
 )
)  
; corrected 21.7.92


