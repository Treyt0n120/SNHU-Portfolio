import java.util.ArrayList;
import java.util.Date;

public class AppointmentService {
    private int idCounter = 0;
    private ArrayList<Appointment> appointments = new ArrayList<>();

    public void addAppointment(Date apptTime, String descript){
        appointments.add(new Appointment(String.valueOf(idCounter), apptTime, descript));
        idCounter++;
    }

    public void deleteAppt(String appID){
        ArrayList<String> idList = generateIDList();
        if(idList.contains(appID)){
            appointments.remove(idList.indexOf(appID));
        }

    }

    public Appointment getApp(String id){
        ArrayList<String> idList = generateIDList();
        if(idList.contains(id)){
            return appointments.get(idList.indexOf(id));
        }
        return null;
    }

    public ArrayList<Appointment> getAppointments() {
        return appointments;
    }

    //utility function to generate list of appt ids in use
    private ArrayList<String> generateIDList(){
        ArrayList<String> takenIDs = new ArrayList<>();
        for (Appointment currAppt : appointments) {
            takenIDs.add(currAppt.getApptID());
        }
        return takenIDs;
    }
}
