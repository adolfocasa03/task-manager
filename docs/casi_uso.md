# Casi d'uso — Task Manager

## Diagramma UML

```plantuml
@startuml
left to right direction
actor Utente
rectangle "Task Manager" {
	usecase "Aggiungere un gruppo" as AddGroup
	usecase "Rinominare un gruppo" as RenameGroup
	usecase "Cambiare la scadenza" as EditDate
	usecase "Eliminare un gruppo" as DeleteGroup
	usecase "Aggiungere un task" as AddTask
	usecase "Modificare nome e descrizione\ndel task" as EditTask
	usecase "Cambiare lo stato di\ncompletamento" as CompleteTask
	usecase "Rimuovere un task" as RemoveTask
}
Utente --> AddGroup
Utente --> RenameGroup
Utente --> EditDate
Utente --> DeleteGroup
Utente --> AddTask
Utente --> EditTask
Utente --> CompleteTask
Utente --> RemoveTask
@enduml
```

## UC1 — Aggiungere un gruppo

- **Attore:** Utente.
- **Precondizioni:** L'applicazione è aperta.
- **Sequenza principale:**
	1. L'utente seleziona **Add Task** nella barra degli strumenti oppure usa `Alt+A`.
	2. L'applicazione aggiunge un gruppo alla vista, inizializzato con nome “New Task Group”, scadenza “Due: 1 Jan” e contatore `0/10`.
- **Sequenze alternative:** Nessuna prevista dall'interfaccia.
- **Postcondizioni:** Il gruppo è visibile e può essere modificato.

## UC2 — Rinominare un gruppo

- **Attore:** Utente.
- **Precondizioni:** È presente un gruppo.
- **Sequenza principale:**
	1. L'utente seleziona il campo del nome del gruppo.
	2. L'utente inserisce o modifica il testo.
- **Sequenze alternative:** Il campo accetta al massimo 20 caratteri.
- **Postcondizioni:** Il campo del gruppo visualizza il nome inserito.

## UC3 — Cambiare la scadenza

- **Attore:** Utente.
- **Precondizioni:** È presente un gruppo.
- **Sequenza principale:**
	1. L'utente apre il menu del gruppo e seleziona **Edit Date**.
	2. L'applicazione mostra il calendario.
	3. L'utente seleziona una data e preme **Edit**.
	4. L'applicazione aggiorna l'etichetta nel formato `Due: giorno mese`.
- **Sequenze alternative:** Se il dialogo viene chiuso senza confermare, la scadenza resta invariata.
- **Postcondizioni:** La scadenza del gruppo mostra la data confermata.

## UC4 — Eliminare un gruppo

- **Attore:** Utente.
- **Precondizioni:** È presente un gruppo.
- **Sequenza principale:**
	1. L'utente apre il menu del gruppo e seleziona **Delete**.
	2. L'applicazione rimuove il gruppo dalla vista.
- **Sequenze alternative:** Non è prevista una richiesta di conferma.
- **Postcondizioni:** Il gruppo, inclusi i task contenuti, non è più visibile.

## UC5 — Aggiungere un task

- **Attore:** Utente.
- **Precondizioni:** È presente un gruppo.
- **Sequenza principale:**
	1. L'utente preme il pulsante `+` del gruppo.
	2. Se il gruppo contiene meno di 10 task, l'applicazione inserisce un task con nome “New Task”, descrizione “Task Description” e casella non selezionata.
	3. L'applicazione aggiorna il contatore del gruppo.
- **Sequenze alternative:** Se il gruppo contiene già 10 task, non viene aggiunto alcun elemento.
- **Postcondizioni:** Il nuovo task è mostrato nel gruppo e il contatore è aggiornato.

## UC6 — Modificare nome e descrizione del task

- **Attore:** Utente.
- **Precondizioni:** È presente un task.
- **Sequenza principale:**
	1. L'utente modifica direttamente il campo del nome e/o quello della descrizione.
- **Sequenze alternative:** Il nome è limitato a 25 caratteri e la descrizione a 30; i campi non accettano caratteri oltre i rispettivi limiti.
- **Postcondizioni:** I campi mostrano i testi inseriti.

## UC7 — Cambiare lo stato di completamento

- **Attore:** Utente.
- **Precondizioni:** È presente un task.
- **Sequenza principale:**
	1. L'utente seleziona la casella accanto al task.
	2. La casella visualizza lo stato selezionato.
- **Sequenze alternative:** Se l'utente seleziona nuovamente la casella, lo stato torna non selezionato.
- **Postcondizioni:** Lo stato del task è rappresentato dalla casella. Non è prevista una gestione separata dei task completati.

## UC8 — Rimuovere un task

- **Attore:** Utente.
- **Precondizioni:** Il gruppo contiene almeno un task.
- **Sequenza principale:**
	1. L'utente preme il pulsante `−` del task.
	2. L'applicazione rimuove il task e aggiorna il contatore.
- **Sequenze alternative:** Nessuna.
- **Postcondizioni:** Il task non è più visibile e il contatore riflette il numero aggiornato di task.
