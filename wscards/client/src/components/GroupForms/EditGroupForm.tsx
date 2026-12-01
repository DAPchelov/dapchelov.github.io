import Paper from '@mui/material/Paper';
import { useContext } from 'react';
import { observer } from 'mobx-react-lite';
import { Context } from '../App'
import { Box, Button } from '@mui/material';
import Grid from '@mui/material/Grid';
import UserSearchForm from './UsersFields/UserSearchForm';
import UserListForm from './UsersFields/UserListForm';

const EditGroupForm: React.FC = () => {
  const store = useContext(Context);

  const pushCallback = () => {
    if (store.groupController.label.length === 0) {
      return (alert('Введите название группы'));
    }
    if (store.groupController.getGroupUsers().find((user) => user.userId === store.groupController.ownerId)) {
      return store.groupController.editGroup(store.authController.userId);
    } else {
      return (alert('Назначьте администратора'));
    }
  };

  return (
    <Paper elevation={2}>
      <Box sx={{ display: 'grid', columnGap: 1, gridTemplateColumns: '4fr 3fr' }}>
        <Box sx={{ display: 'flex', rowGap: 1, flexDirection: 'column', alignItems: 'center', justifyContent: 'stretch' }}>
          <UserListForm />
          <Box sx={{ display: 'grid', columnGap: 1, gridTemplateColumns: '3fr 4fr', width: '100%' }}>
            <Button variant='contained' sx={{ fontSize: 12 }} size='small' color={'error'} onClick={() => store.groupController.deleteGroup(store.groupController._id)}>Удалить группу</Button>
            <Button variant='contained' sx={{ fontSize: 12 }} size='small' onClick={() => pushCallback()}>Сохранить</Button>
          </Box>
        </Box>
        <Box>
          <UserSearchForm />
        </Box>
      </Box>
    </Paper>
  );
};

export default observer(EditGroupForm);
