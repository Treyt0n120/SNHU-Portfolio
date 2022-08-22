import java.util.ArrayList;

public class TaskService {
    private ArrayList<Task> Tasks = new ArrayList<>();
    private int currID = 0;

    public void addTask(String name, String description){
        Tasks.add(new Task(String.valueOf(currID), name, description));
        currID++;
    }

    public Task getTask(String id){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(id)){
            return Tasks.get(idList.indexOf(id));
        }
        return null;
    }

    public ArrayList<Task> getTasks(){
        return Tasks;
    }

    public void deleteTask(String taskID){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(taskID)){
            Tasks.remove(idList.indexOf(taskID));
        }
    }

    public void updateName(String taskID, String newName){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(taskID)){
            Tasks.get(idList.indexOf(taskID)).setName(newName);
        }
    }
    public void updateDescription(String taskID, String newDesc){
        ArrayList<String> idList = generateContactIDList();
        if(idList.contains(taskID)){
            Tasks.get(idList.indexOf(taskID)).setDescription(newDesc);
        }
    }

    //utility function to generate list of task ids in use
    private ArrayList<String> generateContactIDList(){
        ArrayList<String> takenIDs = new ArrayList<String>();
        for (Task currTask : Tasks) {
            takenIDs.add(currTask.getTaskID());
        }
        return takenIDs;
    }
}
