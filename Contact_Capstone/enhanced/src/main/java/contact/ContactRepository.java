package contact;

import java.util.Collection;
import java.util.LinkedHashMap;
import java.util.Map;

/** In-memory storage, separated from business operations. */
public class ContactRepository {
    private final Map<String, Contact> contacts = new LinkedHashMap<>();

    public void save(Contact contact) {
        if (contacts.containsKey(contact.getContactId())) {
            throw new IllegalArgumentException("Contact ID already exists");
        }
        contacts.put(contact.getContactId(), contact);
    }

    public Contact findById(String id) { return contacts.get(id); }

    public boolean remove(String id) { return contacts.remove(id) != null; }

    public Collection<Contact> findAll() { return java.util.List.copyOf(contacts.values()); }
}
