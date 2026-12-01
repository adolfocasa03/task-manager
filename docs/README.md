# Guida d'uso

Task Manager consente di organizzare attività in gruppi. Ogni gruppo può avere
una scadenza e contenere fino a dieci attività. I titoli e le descrizioni si
modificano direttamente nei campi dell'interfaccia; le modifiche sono immediate.

## Funzionalità documentate

- [Creare un gruppo di attività](use-cases/UC01-creare-gruppo.md)
- [Rinominare un gruppo](use-cases/UC02-rinominare-gruppo.md)
- [Impostare la scadenza di un gruppo](use-cases/UC03-impostare-scadenza.md)
- [Aggiungere un'attività a un gruppo](use-cases/UC04-aggiungere-attivita.md)
- [Modificare titolo e descrizione di un'attività](use-cases/UC05-modificare-attivita.md)
- [Contrassegnare un'attività come completata](use-cases/UC06-completare-attivita.md)
- [Eliminare un'attività](use-cases/UC07-eliminare-attivita.md)
- [Eliminare un gruppo](use-cases/UC08-eliminare-gruppo.md)

## Diagramma UML

Il sorgente PlantUML è in [`use-case-diagram.puml`](use-case-diagram.puml).

## Limiti osservabili

I gruppi e le attività esistono solo durante l'esecuzione corrente: l'applicazione
non offre funzioni di salvataggio o caricamento. Un gruppo accetta al massimo
dieci attività. Il titolo di un gruppo è limitato a 20 caratteri, il titolo di
un'attività a 25 e la descrizione a 30. La scadenza viene mostrata nel formato
giorno e mese, senza anno.

La barra degli strumenti contiene anche voci “Favorite” e “Completed”, ma non
sono collegate a funzionalità operative e pertanto non sono descritte come casi
d'uso.
