import java.util.ArrayList;

public class ContactService{
    private ArrayList<Contact> myContacts = new ArrayList<Contact>();
    private int idCounter = 0;


    //function for adding contacts
    public Contact addContact(String firstName, String lastName, String phone, String address){
        //Basic vars
        String contactID = String.valueOf(idCounter);
        idCounter++;

        //functional code
        try {
            Contact toAdd = new Contact(contactID, firstName, lastName, phone, address);
            myContacts.add(toAdd);
            return toAdd;
        } catch (Exception e){
            System.out.println("Error");
            return new Contact("error", "error", "error", "error", "error");
        }

    }

    public ArrayList<Contact> getMyContacts(){
        return myContacts;
    }

    public Contact getContact(String contactID){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(contactID)){
            return myContacts.get(idList.indexOf(contactID));
        }
        return null;
    }

    //delete contact
    public void deleteContact(String contactID){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(contactID)){
            myContacts.remove(idList.indexOf(contactID));
        }
    }

    //update first name
    public void updateFirstName(String idToChange, String newName){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(idToChange)){
            myContacts.get(idList.indexOf(idToChange)).setFirstName(newName);
        }
    }
    //update last name
    public void updateLastName(String idToChange, String newName){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(idToChange)){
            myContacts.get(idList.indexOf(idToChange)).setLastName(newName);
        }
    }
    //update phone
    public void updatePhone(String idToChange, String phone){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(idToChange)){
            myContacts.get(idList.indexOf(idToChange)).setPhone(phone);
        }
    }
    //update address
    public void updateAddress(String idToChange, String address){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(idToChange)){
            myContacts.get(idList.indexOf(idToChange)).setAddress(address);
        }
    }

    //utility function to generate list of Contact ids in use
    private ArrayList<String> generateContactIDList(){
        ArrayList<String> takenIDs = new ArrayList<String>();
        for (Contact myContact : myContacts) {
            takenIDs.add(myContact.getContactID());
        }
        return takenIDs;
    }
}
