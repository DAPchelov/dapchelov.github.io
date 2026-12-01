import Paper from '@mui/material/Paper';
import { useContext, useEffect } from 'react';
import { observer } from 'mobx-react-lite';
import { Context } from '../App'
import { Box, Button } from '@mui/material';
import UserSearchForm from './UsersFields/UserSearchForm';
import UserListForm from './UsersFields/UserListForm';



const NewGroupForm: React.FC = () => {

  const store = useContext(Context);

  const pushCallback = () => {
    if (store.groupController.label.length === 0) {
      return (alert('Введите название группы'));
    }
    if (store.groupController.getGroupUsers().find((user) => user.userId === store.groupController.ownerId)) {
      return store.groupController.createGroup(store.authController.userId);
    } else {
      return (alert('Назначьте администратора группы'));
    }
  };
  useEffect(() => {
    store.groupController.setOwnerId(store.userController.user._id);
  })

  return (
    <Paper elevation={2}>
      <Box sx={{ display: 'grid', columnGap: 1, gridTemplateColumns: '4fr 3fr', padding: 1 }}>
        <Box sx={{ display: 'flex', rowGap: 1, flexDirection: 'column', alignItems: 'center', justifyContent: 'stretch' }}>
          <UserListForm />
          <Button variant={'contained'} sx={{ fontSize: 12, width: '100%' }} size='small' onClick={() => pushCallback()}>Создать группу</Button>
        </Box>
        <UserSearchForm />
      </Box>
    </Paper>
  );
};

export default observer(NewGroupForm);
